// Rift — a circuit-bent Valley Plateau.
//
// The left 12 HP is Plateau, control for control (same mappings, same CV
// behaviour). The right 18 HP exposes every hidden constant of the Dattorro
// algorithm as a knob, arranged by how much each one changes the sound
// (measured offline, see test/impact.py): big knobs at the top = deep bends.
//
// Plateau and the Valley DSP are by Dale Johnson / Valley Audio Soft,
// GPL-3.0-or-later. Rift is distributed under the same licence.

#include "plugin.hpp"
#include "shared/PanelImage.hpp"
#include "shared/PatchMigration.hpp"
#include "dsp/RiftDSP.hpp"
#include "dsp/RiftLimiter.hpp"
#include "RiftRank.hpp"

// Panel themes: the SVG art over the same background photo.
static const int kThemeCount = 2;
static const char* const kThemeNames[kThemeCount] = {"JingleEngle (default)", "jaynothin's practical theme"};
static const char* const kThemeFiles[kThemeCount] = {"res/rift/Rift.svg", "res/rift/Rift-jaynothin.svg"};

using namespace rift;

struct Rift : Module {
    enum ParamId {
        DRY_PARAM, WET_PARAM, PRE_DELAY_PARAM,
        INPUT_LOW_DAMP_PARAM, INPUT_HIGH_DAMP_PARAM,
        SIZE_PARAM, DIFFUSION_PARAM, DECAY_PARAM,
        REVERB_HIGH_DAMP_PARAM, REVERB_LOW_DAMP_PARAM,
        MOD_SPEED_PARAM, MOD_SHAPE_PARAM, MOD_DEPTH_PARAM,
        FREEZE_PARAM, CLEAR_PARAM, FREEZE_TOGGLE_PARAM,
        DRY_CV_PARAM, WET_CV_PARAM, INPUT_LOW_DAMP_CV_PARAM, INPUT_HIGH_DAMP_CV_PARAM,
        SIZE_CV_PARAM, DIFFUSION_CV_PARAM, DECAY_CV_PARAM,
        REVERB_HIGH_DAMP_CV_PARAM, REVERB_LOW_DAMP_CV_PARAM,
        MOD_SPEED_CV_PARAM, MOD_SHAPE_CV_PARAM, MOD_DEPTH_CV_PARAM,
        TUNED_MODE_PARAM, DIFFUSE_INPUT_PARAM,
        BEND_AMOUNT_PARAM, BEND_RESET_PARAM,
        ENUMS(BEND_PARAM, NUM_BENDS),
        ENUMS(BEND_CV_PARAM, NUM_BENDS),
        BEND_RANDOM_PARAM,
        BEND_SLEW_PARAM,
        BEND_SLEW_CV_PARAM,
        // Bend locks (2.8.5): a locked knob is left alone by RANDOM
        ENUMS(BEND_LOCK_PARAM, NUM_BENDS),
        LOCK_INVERT_PARAM, LOCK_RESET_PARAM, LOCK_RANDOM_PARAM,
        PARAMS_LEN
    };
    enum InputId {
        LEFT_INPUT, RIGHT_INPUT,
        DRY_CV_INPUT, WET_CV_INPUT, PRE_DELAY_CV_INPUT,
        INPUT_LOW_DAMP_CV_INPUT, INPUT_HIGH_DAMP_CV_INPUT,
        SIZE_CV_INPUT, DIFFUSION_CV_INPUT, DECAY_CV_INPUT,
        REVERB_HIGH_DAMP_CV_INPUT, REVERB_LOW_DAMP_CV_INPUT,
        MOD_SPEED_CV_INPUT, MOD_SHAPE_CV_INPUT, MOD_DEPTH_CV_INPUT,
        FREEZE_CV_INPUT, CLEAR_CV_INPUT,
        BEND_AMOUNT_CV_INPUT,
        ENUMS(BEND_CV_INPUT, NUM_BENDS),
        BEND_RESET_TRIG_INPUT, BEND_RANDOM_TRIG_INPUT,
        BEND_SLEW_CV_INPUT,
        LOCK_INVERT_TRIG_INPUT, LOCK_RESET_TRIG_INPUT, LOCK_RANDOM_TRIG_INPUT,
        INPUTS_LEN
    };
    enum OutputId { LEFT_OUTPUT, RIGHT_OUTPUT, OUTPUTS_LEN };
    enum LightId {
        FREEZE_LIGHT, CLEAR_LIGHT, FREEZE_TOGGLE_LIGHT, TUNED_MODE_LIGHT, DIFFUSE_INPUT_LIGHT,
        GUARD_LIGHT, BEND_RESET_LIGHT, BEND_RANDOM_LIGHT,
        LIMIT_LIGHT,
        ENUMS(BEND_LOCK_LIGHT, NUM_BENDS),
        LOCK_INVERT_LIGHT, LOCK_RESET_LIGHT, LOCK_RANDOM_LIGHT,
        LIGHTS_LEN
    };

    // Plateau constants
    static constexpr float sizeMin = 0.0025f, sizeMax = 4.0f;
    static constexpr float decayMax = 0.9999f;
    static constexpr float modSpeedMin = 0.f, modSpeedMax = 1.f;
    static constexpr float modDepthMin = 0.f, modDepthMax = 16.f;
    static constexpr float modShapeMin = 0.001f, modShapeMax = 0.999f;
    static constexpr float preDelayNormSens = 0.1f, preDelayLowSens = 0.05f;
    static constexpr float minus20dBGain = 0.1f, minus18dBGain = 0.12589254f, zerodBGain = 1.f;
    static constexpr float saturatorPreGain = 0.111f, saturatorDrive = 0.95f, saturatorPostGain = 9.999f;

    RiftReverb reverb;
    LinearEnvelope envelope;

    // Plateau state
    float wet = 0.5f, dry = 1.f, preDelay = 0.f, size = 1.f, diffusion = 1.f, decay = 0.f;
    float inputSensitivity = minus18dBGain;
    float inputDampLow = 0.f, inputDampHigh = 10.f, reverbDampLow = 0.f, reverbDampHigh = 10.f;
    float modSpeed = 0.1f, modShape = 0.5f, modDepth = 0.f;
    bool freezeButtonState = false, freezeToggle = false, freeze = false, frozen = false;
    int preDelayCVSensState = 0, inputSensitivityState = 0;
    bool softDriveOutput = false;
    // Output limiter (Rift addition): on by default, ceiling picked in the menu
    OutputLimiter limiter;
    bool limiterOn = true;
    int limiterCeilingIdx = 1;
    // Panel theme, saved with the patch: 0 = JingleEngle (default),
    // 1 = "jaynothin's practical theme" by Jay.
    int theme = 0;
    static constexpr float kCeilings[3] = {5.f, 8.f, 10.f};
    bool clear = false, cleared = true, fadeOut = false, fadeIn = false;
    float leftInput = 0.f, rightInput = 0.f;
    int tuned = 0;
    float diffuseInput = 1.f;

    // Bend bookkeeping
    int bendCounter = 0;
    float lastSlewKnob = -1.f;
    dsp::SchmittTrigger bendResetTrigger, bendRandomTrigger;      // panel buttons
    dsp::SchmittTrigger resetTrigIn, randomTrigIn;               // trigger inputs
    // Lock group: INVERT, RESET (unlock all), RANDOM (pick which are locked)
    dsp::SchmittTrigger lockBtn[3], lockTrigIn[3];
    dsp::ClockDivider lightDivider;

    Rift() {
        config(PARAMS_LEN, INPUTS_LEN, OUTPUTS_LEN, LIGHTS_LEN);

        // ---- Plateau controls (identical ranges/defaults/display to Plateau) ----
        configParam(DRY_PARAM, 0.f, 1.f, 1.f, "Dry level", "%", 0.f, 100.f);
        configParam(WET_PARAM, 0.f, 1.f, 0.5f, "Wet level", "%", 0.f, 100.f);
        configParam(PRE_DELAY_PARAM, 0.f, 0.5f, 0.f, "Pre-delay", "ms", 0.f, 1000.f);
        configParam(INPUT_LOW_DAMP_PARAM, 0.f, 10.f, 10.f, "Input low cut", "Hz", 2.f, 13.75f);
        configParam(INPUT_HIGH_DAMP_PARAM, 0.f, 10.f, 10.f, "Input high cut", "Hz", 2.f, 13.75f);
        configParam(SIZE_PARAM, 0.f, 1.f, 0.5f, "Size", "%", 0.f, 100.f);
        configParam(DIFFUSION_PARAM, 0.f, 10.f, 10.f, "Diffusion", "%", 0.f, 10.f);
        configParam(DECAY_PARAM, 0.1f, 0.9999f, 0.54995f, "Decay", "%", 0.f, 111.12345816f, -11.11234582f);
        configParam(REVERB_LOW_DAMP_PARAM, 0.f, 10.f, 10.f, "Reverb low cut", "Hz", 2.f, 13.75f);
        configParam(REVERB_HIGH_DAMP_PARAM, 0.f, 10.f, 10.f, "Reverb high cut", "Hz", 2.f, 13.75f);
        configParam(MOD_SPEED_PARAM, 0.f, 1.f, 0.f, "Modulation rate", "%", 0.f, 100.f);
        configParam(MOD_DEPTH_PARAM, 0.f, 16.f, 0.5f, "Modulation depth", "%", 0.f, 6.25f);
        configParam(MOD_SHAPE_PARAM, 0.f, 1.f, 0.5f, "Modulation shape", "%", 0.f, 200.f, -100.f);

        configParam(DRY_CV_PARAM, -1.f, 1.f, 0.f, "Dry CV depth", "x");
        configParam(WET_CV_PARAM, -1.f, 1.f, 0.f, "Wet CV depth", "x");
        configParam(INPUT_LOW_DAMP_CV_PARAM, -1.f, 1.f, 0.f, "Input low cut CV", "x");
        configParam(INPUT_HIGH_DAMP_CV_PARAM, -1.f, 1.f, 0.f, "Input high cut CV", "x");
        configParam(SIZE_CV_PARAM, -1.f, 1.f, 0.f, "Size CV", "x");
        configParam(DIFFUSION_CV_PARAM, -1.f, 1.f, 0.f, "Diffusion CV", "x");
        configParam(DECAY_CV_PARAM, -1.f, 1.f, 0.f, "Decay CV", "x");
        configParam(REVERB_LOW_DAMP_CV_PARAM, -1.f, 1.f, 0.f, "Reverb low cut CV", "x");
        configParam(REVERB_HIGH_DAMP_CV_PARAM, -1.f, 1.f, 0.f, "Reverb high cut CV", "x");
        configParam(MOD_SPEED_CV_PARAM, -1.f, 1.f, 0.f, "Mod speed CV", "x");
        configParam(MOD_SHAPE_CV_PARAM, -1.f, 1.f, 0.f, "Mod shape CV", "x");
        configParam(MOD_DEPTH_CV_PARAM, -1.f, 1.f, 0.f, "Mod depth CV", "x");

        configButton(FREEZE_PARAM, "Hold");
        configSwitch(FREEZE_TOGGLE_PARAM, 0.f, 1.f, 0.f, "Hold mode", {"Momentary", "Latch"});
        configButton(CLEAR_PARAM, "Clear");
        configSwitch(TUNED_MODE_PARAM, 0.f, 1.f, 0.f, "Tuned mode", {"Off", "On"});
        configSwitch(DIFFUSE_INPUT_PARAM, 0.f, 1.f, 1.f, "Diffuse input", {"Off", "On"});

        // ---- Bends ----
        for (int i = 0; i < NUM_BENDS; ++i) {
            const BendSpec& s = kBends[i];
            ParamQuantity* pq = nullptr;
            switch (s.kind) {
                case OCT:   pq = configParam(BEND_PARAM + i, s.minV, s.maxV, s.defV, s.name, "×", 2.f, 1.f); break;
                case LOGHZ: pq = configParam(BEND_PARAM + i, s.minV, s.maxV, s.defV, s.name, " Hz", 2.f, 1.f); break;
                case DEG:   pq = configParam(BEND_PARAM + i, s.minV, s.maxV, s.defV, s.name, "°"); break;
                default:    pq = configParam(BEND_PARAM + i, s.minV, s.maxV, s.defV, s.name); break;
            }
            int rank = 0;
            for (int r = 0; r < NUM_BENDS; ++r) if (kImpactOrder[r] == i) rank = r + 1;
            pq->description = string::f("Impact rank #%d of %d (stock Plateau value: %g)", rank, NUM_BENDS, s.stock);
            configParam(BEND_CV_PARAM + i, -1.f, 1.f, 0.f, string::f("%s CV", s.name), "%", 0.f, 100.f);
            configInput(BEND_CV_INPUT + i, string::f("%s CV (±10 V × attenuverter sweeps the full range)", s.name));
        }
        configParam(BEND_AMOUNT_PARAM, 0.f, 1.f, 1.f, "Bend amount (stock ↔ bent)", "%", 0.f, 100.f);
        configButton(BEND_RESET_PARAM, "Reset all bends to stock Plateau");
        configButton(BEND_RANDOM_PARAM, "Randomize all bends (within safe limits)");
        configInput(BEND_RESET_TRIG_INPUT, "Stock trigger (resets all bends)");
        configInput(BEND_RANDOM_TRIG_INPUT, "Random trigger (randomizes all bends)");
        // 1 ms .. 2 s, exponential; default 50 ms (enough to stop knob clicks)
        configParam(BEND_SLEW_PARAM, 0.f, 1.f, 0.5147f, "Bend slew (glide time for all bend knobs and their CV)", " ms", 2000.f, 1.f);
        configParam(BEND_SLEW_CV_PARAM, -1.f, 1.f, 0.f, "Bend slew CV", "%", 0.f, 100.f);
        configInput(BEND_SLEW_CV_INPUT, "Bend slew CV (±10 V × attenuverter sweeps the full range)");

        // ---- Bend locks ----
        for (int i = 0; i < NUM_BENDS; ++i) {
            SwitchQuantity* lq = configSwitch(BEND_LOCK_PARAM + i, 0.f, 1.f, 0.f, string::f("%s lock", kBends[i].name),
                                              {"Unlocked (RANDOM can change it)", "Locked (RANDOM leaves it alone)"});
            lq->randomizeEnabled = false;   // Rack's own randomize never flips a lock
            configLight(BEND_LOCK_LIGHT + i, string::f("%s locked", kBends[i].name));
        }
        configButton(LOCK_INVERT_PARAM, "Invert locks (locked knobs unlock, unlocked knobs lock)");
        configButton(LOCK_RESET_PARAM, "Reset locks (unlock every knob)");
        configButton(LOCK_RANDOM_PARAM, "Randomize locks (lock a random half of the knobs)");
        configInput(LOCK_INVERT_TRIG_INPUT, "Invert locks trigger");
        configInput(LOCK_RESET_TRIG_INPUT, "Reset locks trigger");
        configInput(LOCK_RANDOM_TRIG_INPUT, "Randomize locks trigger");

        configInput(LEFT_INPUT, "Left");
        configInput(RIGHT_INPUT, "Right");
        configInput(DRY_CV_INPUT, "Dry level CV");
        configInput(WET_CV_INPUT, "Wet level CV");
        configInput(PRE_DELAY_CV_INPUT, "Pre-delay CV");
        configInput(INPUT_LOW_DAMP_CV_INPUT, "Input low cut CV");
        configInput(INPUT_HIGH_DAMP_CV_INPUT, "Input high cut CV");
        configInput(SIZE_CV_INPUT, "Size CV");
        configInput(DIFFUSION_CV_INPUT, "Diffusion CV");
        configInput(DECAY_CV_INPUT, "Decay CV");
        configInput(REVERB_HIGH_DAMP_CV_INPUT, "Reverb high cut CV");
        configInput(REVERB_LOW_DAMP_CV_INPUT, "Reverb low cut CV");
        configInput(MOD_SPEED_CV_INPUT, "Mod. speed CV");
        configInput(MOD_SHAPE_CV_INPUT, "Mod. shape CV");
        configInput(MOD_DEPTH_CV_INPUT, "Mod. depth CV");
        configInput(FREEZE_CV_INPUT, "Hold");
        configInput(CLEAR_CV_INPUT, "Clear");
        configInput(BEND_AMOUNT_CV_INPUT, "Bend amount CV (0–10 V, added to knob)");
        configOutput(LEFT_OUTPUT, "Left");
        configOutput(RIGHT_OUTPUT, "Right");
        configBypass(LEFT_INPUT, LEFT_OUTPUT);
        configBypass(RIGHT_INPUT, RIGHT_OUTPUT);

        configLight(GUARD_LIGHT, "Runaway guard active");
        configLight(LIMIT_LIGHT, "Output limiter reducing gain");

        reverb.setSampleRate(APP->engine->getSampleRate());
        envelope.setSampleRate(APP->engine->getSampleRate());
        envelope.setTime(0.004f);
        envelope.value = 1.f;
        limiter.setSampleRate(APP->engine->getSampleRate());
        lightDivider.setDivision(256);
    }

    void onSampleRateChange(const SampleRateChangeEvent& e) override {
        reverb.setSampleRate(e.sampleRate);
        lastSlewKnob = -1.f;
        envelope.setSampleRate(e.sampleRate);
        limiter.setSampleRate(e.sampleRate);
        limiter.reset();
        bendCounter = 0;
        pushBends();
    }

    void onReset(const ResetEvent& e) override {
        Module::onReset(e);
        params[FREEZE_TOGGLE_PARAM].setValue(0.f);
        params[TUNED_MODE_PARAM].setValue(0.f);
        params[DIFFUSE_INPUT_PARAM].setValue(1.f);
        reverb.clear();
    }

    void resetBends() {
        for (int i = 0; i < NUM_BENDS; ++i)
            params[BEND_PARAM + i].setValue(kBends[i].defV);
    }

    bool bendLocked(int i) { return params[BEND_LOCK_PARAM + i].getValue() > 0.5f; }

    // RANDOM (button, trigger, menu): every unlocked knob gets a new value
    void randomizeBends() {
        for (int i = 0; i < NUM_BENDS; ++i)
            if (!bendLocked(i))
                params[BEND_PARAM + i].setValue(kBends[i].minV + random::uniform() * (kBends[i].maxV - kBends[i].minV));
    }

    void invertLocks() {
        for (int i = 0; i < NUM_BENDS; ++i) params[BEND_LOCK_PARAM + i].setValue(bendLocked(i) ? 0.f : 1.f);
    }
    void resetLocks() {
        for (int i = 0; i < NUM_BENDS; ++i) params[BEND_LOCK_PARAM + i].setValue(0.f);
    }
    void randomizeLocks() {
        for (int i = 0; i < NUM_BENDS; ++i) params[BEND_LOCK_PARAM + i].setValue(random::uniform() < 0.5f ? 1.f : 0.f);
    }

    // Rack's own Randomize (Ctrl+R) also leaves locked knobs where they are.
    void onRandomize(const RandomizeEvent& e) override {
        float keep[NUM_BENDS];
        for (int i = 0; i < NUM_BENDS; ++i) keep[i] = params[BEND_PARAM + i].getValue();
        Module::onRandomize(e);
        for (int i = 0; i < NUM_BENDS; ++i)
            if (bendLocked(i)) params[BEND_PARAM + i].setValue(keep[i]);
    }

    void pushBends() {
        float amount = params[BEND_AMOUNT_PARAM].getValue();
        if (inputs[BEND_AMOUNT_CV_INPUT].isConnected())
            amount += inputs[BEND_AMOUNT_CV_INPUT].getVoltage() * 0.1f;
        amount = clamp(amount, 0.f, 1.f);
        float slewKnob = params[BEND_SLEW_PARAM].getValue();
        if (inputs[BEND_SLEW_CV_INPUT].isConnected())
            slewKnob = clamp(slewKnob + inputs[BEND_SLEW_CV_INPUT].getVoltage() * 0.1f
                                        * params[BEND_SLEW_CV_PARAM].getValue(), 0.f, 1.f);
        if (std::fabs(slewKnob - lastSlewKnob) > 1e-5f) {   // pow() only when SLEW (or its CV) moves
            lastSlewKnob = slewKnob;
            reverb.setSlew(0.001 * std::pow(2000.0, (double)slewKnob));
        }
        for (int i = 0; i < NUM_BENDS; ++i) {
            const BendSpec& s = kBends[i];
            float v = params[BEND_PARAM + i].getValue();
            if (inputs[BEND_CV_INPUT + i].isConnected())
                v += inputs[BEND_CV_INPUT + i].getVoltage() * 0.1f * params[BEND_CV_PARAM + i].getValue() * (s.maxV - s.minV);
            v = clamp(v, s.minV, s.maxV);   // CV can never push past the tested limits
            reverb.setBend(i, s.defV + (v - s.defV) * amount);
        }
    }

    void process(const ProcessArgs& args) override {
        // STOCK / RANDOM: panel button or a trigger (rising edge past ~1 V) at the jack
        const bool resetBtn = bendResetTrigger.process(params[BEND_RESET_PARAM].getValue());
        const bool resetIn = resetTrigIn.process(inputs[BEND_RESET_TRIG_INPUT].getVoltage(), 0.1f, 1.f);
        if (resetBtn || resetIn) {
            resetBends();
            bendCounter = 0;
        }
        // Lock group: panel button or trigger (rising edge past ~1 V)
        for (int k = 0; k < 3; ++k) {
            const bool b = lockBtn[k].process(params[LOCK_INVERT_PARAM + k].getValue());
            const bool t = lockTrigIn[k].process(inputs[LOCK_INVERT_TRIG_INPUT + k].getVoltage(), 0.1f, 1.f);
            if (b || t) {
                if (k == 0) invertLocks();
                else if (k == 1) resetLocks();
                else randomizeLocks();
            }
        }
        const bool randomBtn = bendRandomTrigger.process(params[BEND_RANDOM_PARAM].getValue());
        const bool randomIn = randomTrigIn.process(inputs[BEND_RANDOM_TRIG_INPUT].getVoltage(), 0.1f, 1.f);
        if (randomBtn || randomIn) {
            randomizeBends();
            bendCounter = 0;
        }
        // Bends (and their CV) are re-read every 16 samples (each one costs a pow()).
        if (bendCounter-- <= 0) {
            bendCounter = 15;
            pushBends();
        }

        getParameters();

        leftInput = clamp(leftInput, -10.f, 10.f);
        rightInput = clamp(rightInput, -10.f, 10.f);

        reverb.setTimeScale(size);
        reverb.setPreDelay(clamp(preDelay, 0.f, 1.f));
        reverb.setInputLowCutPitch(inputDampLow);
        reverb.setInputHighCutPitch(inputDampHigh);
        reverb.enableInputDiffusion(diffuseInput > 0.5f);
        reverb.setDecay(decay);
        reverb.setDiffusion(diffusion);
        reverb.setTankLowCutPitch(reverbDampLow);
        reverb.setTankHighCutPitch(reverbDampHigh);
        reverb.setModSpeed(modSpeed);
        reverb.setModDepth(modDepth);
        reverb.setModShape(modShape);

        reverb.process(leftInput * minus20dBGain * inputSensitivity * envelope.value,
                       rightInput * minus20dBGain * inputSensitivity * envelope.value);

        float leftOutput = leftInput * dry + (float)reverb.outL() * wet * envelope.value;
        float rightOutput = rightInput * dry + (float)reverb.outR() * wet * envelope.value;

        if (softDriveOutput) {
            leftOutput = tanhDrive(leftOutput * saturatorPreGain, saturatorDrive) * saturatorPostGain;
            rightOutput = tanhDrive(rightOutput * saturatorPreGain, saturatorDrive) * saturatorPostGain;
        }
        // Never let a non-finite value onto a cable.
        if (!std::isfinite(leftOutput)) leftOutput = 0.f;
        if (!std::isfinite(rightOutput)) rightOutput = 0.f;
        // Output limiter: stereo-linked brickwall, no lookahead, untouched below the ceiling
        if (limiterOn) {
            limiter.ceiling = kCeilings[clamp(limiterCeilingIdx, 0, 2)];
            limiter.process(leftOutput, rightOutput);
        }
        outputs[LEFT_OUTPUT].setVoltage(clamp(leftOutput, -10.f, 10.f));
        outputs[RIGHT_OUTPUT].setVoltage(clamp(rightOutput, -10.f, 10.f));

        if (lightDivider.process()) {
            const float dt = args.sampleTime * lightDivider.getDivision();
            lights[FREEZE_TOGGLE_LIGHT].setBrightness(freezeToggle ? 1.f : 0.f);
            lights[FREEZE_LIGHT].setBrightness(freeze ? 1.f : 0.f);
            lights[TUNED_MODE_LIGHT].setBrightness(tuned ? 1.f : 0.f);
            lights[DIFFUSE_INPUT_LIGHT].setBrightness(diffuseInput > 0.5f ? 1.f : 0.f);
            lights[CLEAR_LIGHT].setBrightness(clear ? 1.f : 0.f);
            lights[GUARD_LIGHT].setBrightnessSmooth(reverb.guardLevel() < 0.999 ? 1.f : 0.f, dt);
            // brightness follows gain reduction: dim at a touch, full at 6 dB or more
            lights[LIMIT_LIGHT].setBrightnessSmooth(limiterOn ? clamp(limiter.reductionDb() / 6.f + (limiter.active() ? 0.15f : 0.f), 0.f, 1.f) : 0.f, dt);
            lights[BEND_RESET_LIGHT].setBrightness(
                (params[BEND_RESET_PARAM].getValue() > 0.f || resetTrigIn.isHigh()) ? 1.f : 0.f);
            lights[BEND_RANDOM_LIGHT].setBrightness(
                (params[BEND_RANDOM_PARAM].getValue() > 0.f || randomTrigIn.isHigh()) ? 1.f : 0.f);
            for (int i = 0; i < NUM_BENDS; ++i)
                lights[BEND_LOCK_LIGHT + i].setBrightness(bendLocked(i) ? 1.f : 0.f);
            for (int k = 0; k < 3; ++k)
                lights[LOCK_INVERT_LIGHT + k].setBrightness(
                    (params[LOCK_INVERT_PARAM + k].getValue() > 0.f || lockTrigIn[k].isHigh()) ? 1.f : 0.f);
        }
    }

    // Verbatim port of Plateau::getParameters() (attenuverters and all).
    void getParameters() {
        freezeToggle = params[FREEZE_TOGGLE_PARAM].getValue() > 0.f;
        tuned = params[TUNED_MODE_PARAM].getValue() > 0.5f ? 1 : 0;
        diffuseInput = params[DIFFUSE_INPUT_PARAM].getValue();

        if ((params[FREEZE_PARAM].getValue() > 0.5f || inputs[FREEZE_CV_INPUT].getVoltage() > 0.5f) && !freezeButtonState) {
            freeze = freezeToggle ? !freeze : true;
            freezeButtonState = true;
        }
        else if (params[FREEZE_PARAM].getValue() <= 0.5f && inputs[FREEZE_CV_INPUT].getVoltage() <= 0.5f && freezeButtonState) {
            freeze = freezeToggle ? freeze : false;
            freezeButtonState = false;
        }
        if (freeze && !frozen) { frozen = true; reverb.freeze(true); }
        else if (!freeze && frozen) { frozen = false; reverb.freeze(false); }

        if ((params[CLEAR_PARAM].getValue() > 0.5f || inputs[CLEAR_CV_INPUT].getVoltage() > 0.5f) && !clear && cleared) {
            cleared = false;
            clear = true;
        }
        else if ((params[CLEAR_PARAM].getValue() <= 0.5f && inputs[CLEAR_CV_INPUT].getVoltage() <= 0.5f) && cleared) {
            clear = false;
        }
        if (clear) {
            if (!cleared && !fadeOut && !fadeIn) {
                fadeOut = true;
                envelope.setStartEnd(1.f, 0.f);
                envelope.trigger();
            }
            if (fadeOut && envelope.justFinished) {
                reverb.clear();
                fadeOut = false;
                fadeIn = true;
                envelope.setStartEnd(0.f, 1.f);
                envelope.trigger();
            }
            if (fadeIn && envelope.justFinished) {
                fadeIn = false;
                cleared = true;
                envelope.value = 1.f;
            }
        }
        envelope.process();

        float preDelayCVSens = preDelayCVSensState ? preDelayLowSens : preDelayNormSens;
        preDelay = params[PRE_DELAY_PARAM].getValue();
        if (inputs[PRE_DELAY_CV_INPUT].isConnected())   // pow() only when CV is patched
            preDelay += 0.5f * (std::pow(2.f, inputs[PRE_DELAY_CV_INPUT].getVoltage() * preDelayCVSens) - 1.f);

        size = inputs[SIZE_CV_INPUT].getVoltage() * params[SIZE_CV_PARAM].getValue() * 0.1f;
        size += params[SIZE_PARAM].getValue();
        if (tuned) {
            size = sizeMin * std::pow(2.f, size * 5.f);
            size = clamp(size, sizeMin, 2.5f);
        }
        else {
            size *= size;
            size = rescale(size, 0.f, 1.f, 0.01f, sizeMax);
            size = clamp(size, 0.01f, sizeMax);
        }

        diffusion = inputs[DIFFUSION_CV_INPUT].getVoltage() * params[DIFFUSION_CV_PARAM].getValue();
        diffusion += params[DIFFUSION_PARAM].getValue();
        diffusion = clamp(diffusion, 0.f, 10.f);

        decay = rescale(inputs[DECAY_CV_INPUT].getVoltage() * params[DECAY_CV_PARAM].getValue(), 0.f, 10.f, 0.1f, 0.999f);
        decay += params[DECAY_PARAM].getValue();
        decay = clamp(decay, 0.1f, decayMax);
        decay = 1.f - decay;
        decay = 1.f - decay * decay;

        inputDampLow = inputs[INPUT_LOW_DAMP_CV_INPUT].getVoltage() * params[INPUT_LOW_DAMP_CV_PARAM].getValue();
        inputDampLow += params[INPUT_LOW_DAMP_PARAM].getValue() + 5.f;
        inputDampLow = 10.f - clamp(inputDampLow, 0.f, 10.f);

        inputDampHigh = inputs[INPUT_HIGH_DAMP_CV_INPUT].getVoltage() * params[INPUT_HIGH_DAMP_CV_PARAM].getValue();
        inputDampHigh += params[INPUT_HIGH_DAMP_PARAM].getValue() + 5.f;
        inputDampHigh = clamp(inputDampHigh, 0.f, 10.f);

        reverbDampLow = inputs[REVERB_LOW_DAMP_CV_INPUT].getVoltage() * params[REVERB_LOW_DAMP_CV_PARAM].getValue();
        reverbDampLow += params[REVERB_LOW_DAMP_PARAM].getValue() + 5.f;
        reverbDampLow = 10.f - clamp(reverbDampLow, 0.f, 10.f);

        reverbDampHigh = inputs[REVERB_HIGH_DAMP_CV_INPUT].getVoltage() * params[REVERB_HIGH_DAMP_CV_PARAM].getValue();
        reverbDampHigh += params[REVERB_HIGH_DAMP_PARAM].getValue() + 5.f;
        reverbDampHigh = clamp(reverbDampHigh, 0.f, 10.f);

        modSpeed = inputs[MOD_SPEED_CV_INPUT].getVoltage() * params[MOD_SPEED_CV_PARAM].getValue() * 0.1f;
        modSpeed += params[MOD_SPEED_PARAM].getValue();
        modSpeed = clamp(modSpeed, modSpeedMin, modSpeedMax);
        modSpeed *= modSpeed;
        modSpeed = modSpeed * 99.f + 1.f;

        modShape = inputs[MOD_SHAPE_CV_INPUT].getVoltage() * params[MOD_SHAPE_CV_PARAM].getValue() * 0.1f;
        modShape += params[MOD_SHAPE_PARAM].getValue();
        modShape = rescale(modShape, 0.f, 1.f, modShapeMin, modShapeMax);
        modShape = clamp(modShape, modShapeMin, modShapeMax);

        modDepth = inputs[MOD_DEPTH_CV_INPUT].getVoltage() * params[MOD_DEPTH_CV_PARAM].getValue();
        modDepth = rescale(modDepth, 0.f, 10.f, modDepthMin, modDepthMax);
        modDepth += params[MOD_DEPTH_PARAM].getValue();
        modDepth = clamp(modDepth, modDepthMin, modDepthMax);

        leftInput = inputs[LEFT_INPUT].getVoltageSum();
        rightInput = inputs[RIGHT_INPUT].getVoltageSum();
        if (!inputs[LEFT_INPUT].isConnected() && inputs[RIGHT_INPUT].isConnected())
            leftInput = rightInput;
        else if (inputs[LEFT_INPUT].isConnected() && !inputs[RIGHT_INPUT].isConnected())
            rightInput = leftInput;

        inputSensitivity = inputSensitivityState ? minus18dBGain : zerodBGain;

        dry = inputs[DRY_CV_INPUT].getVoltage() * params[DRY_CV_PARAM].getValue();
        dry += params[DRY_PARAM].getValue();
        dry = clamp(dry, 0.f, 1.f);

        wet = inputs[WET_CV_INPUT].getVoltage() * params[WET_CV_PARAM].getValue();
        wet += params[WET_PARAM].getValue();
        wet = clamp(wet, 0.f, 1.f) * 10.f;
    }

    json_t* dataToJson() override {
        json_t* rootJ = json_object();
        json_object_set_new(rootJ, "frozen", json_boolean(freeze));
        json_object_set_new(rootJ, "preDelayCVSens", json_integer(preDelayCVSensState));
        json_object_set_new(rootJ, "inputSensitivity", json_integer(inputSensitivityState));
        json_object_set_new(rootJ, "outputSaturation", json_boolean(softDriveOutput));
        json_object_set_new(rootJ, "runawayGuard", json_boolean(reverb.runawayGuard));
        json_object_set_new(rootJ, "outputLimiter", json_boolean(limiterOn));
        json_object_set_new(rootJ, "limiterCeiling", json_integer(limiterCeilingIdx));
        json_object_set_new(rootJ, "theme", json_integer(theme));
        return rootJ;
    }

    void dataFromJson(json_t* rootJ) override {
        if (json_t* j = json_object_get(rootJ, "frozen")) freeze = json_boolean_value(j);
        if (json_t* j = json_object_get(rootJ, "preDelayCVSens")) preDelayCVSensState = (int)json_integer_value(j);
        if (json_t* j = json_object_get(rootJ, "inputSensitivity")) inputSensitivityState = (int)json_integer_value(j);
        if (json_t* j = json_object_get(rootJ, "outputSaturation")) softDriveOutput = json_boolean_value(j);
        if (json_t* j = json_object_get(rootJ, "runawayGuard")) reverb.runawayGuard = json_boolean_value(j);
        if (json_t* j = json_object_get(rootJ, "outputLimiter")) limiterOn = json_boolean_value(j);
        if (json_t* j = json_object_get(rootJ, "limiterCeiling")) limiterCeilingIdx = clamp((int)json_integer_value(j), 0, 2);
        if (json_t* j = json_object_get(rootJ, "theme")) theme = clamp((int)json_integer_value(j), 0, kThemeCount - 1);
    }
};

// ---------------------------------------------------------------------------
// Panel layout (millimetres). 41 HP: Plateau 12 HP on the left, bends 29 HP.

static constexpr float kPanelW = 208.28f;
static constexpr float kSplitX = 60.96f;   // 12 HP

// Plateau section cells: knob, attenuverter, CV jack
struct CellDef { int param, atten, input; const char* label; };
static const CellDef kCells[12] = {
    {Rift::DRY_PARAM, Rift::DRY_CV_PARAM, Rift::DRY_CV_INPUT, "DRY"},
    {Rift::WET_PARAM, Rift::WET_CV_PARAM, Rift::WET_CV_INPUT, "WET"},
    {Rift::SIZE_PARAM, Rift::SIZE_CV_PARAM, Rift::SIZE_CV_INPUT, "SIZE"},
    {Rift::INPUT_LOW_DAMP_PARAM, Rift::INPUT_LOW_DAMP_CV_PARAM, Rift::INPUT_LOW_DAMP_CV_INPUT, "IN LO CUT"},
    {Rift::INPUT_HIGH_DAMP_PARAM, Rift::INPUT_HIGH_DAMP_CV_PARAM, Rift::INPUT_HIGH_DAMP_CV_INPUT, "IN HI CUT"},
    {Rift::DIFFUSION_PARAM, Rift::DIFFUSION_CV_PARAM, Rift::DIFFUSION_CV_INPUT, "DIFFUSION"},
    {Rift::REVERB_LOW_DAMP_PARAM, Rift::REVERB_LOW_DAMP_CV_PARAM, Rift::REVERB_LOW_DAMP_CV_INPUT, "VERB LO CUT"},
    {Rift::REVERB_HIGH_DAMP_PARAM, Rift::REVERB_HIGH_DAMP_CV_PARAM, Rift::REVERB_HIGH_DAMP_CV_INPUT, "VERB HI CUT"},
    {Rift::DECAY_PARAM, Rift::DECAY_CV_PARAM, Rift::DECAY_CV_INPUT, "DECAY"},
    {Rift::MOD_SPEED_PARAM, Rift::MOD_SPEED_CV_PARAM, Rift::MOD_SPEED_CV_INPUT, "SPEED"},
    {Rift::MOD_SHAPE_PARAM, Rift::MOD_SHAPE_CV_PARAM, Rift::MOD_SHAPE_CV_INPUT, "SHAPE"},
    {Rift::MOD_DEPTH_PARAM, Rift::MOD_DEPTH_CV_PARAM, Rift::MOD_DEPTH_CV_INPUT, "DEPTH"},
};
static constexpr float kIoY = 18.8f;
// Plateau-section control positions in mm (knob, attenuverter, CV jack),
// generated from tools/make_panel.py plateau_cell(): laid out like Plateau's
// panel, DRY|WET / IN LO|IN HI / SIZE DIFFUSION DECAY / VERB LO|HI / MOD x3.
struct CellPos { float k[2], a[2], j[2]; };
static const CellPos kCellPos[12] = {
    {{8.10f, 33.00f}, {18.30f, 33.00f}, {25.90f, 33.00f}},  // DRY
    {{37.18f, 33.00f}, {47.38f, 33.00f}, {54.98f, 33.00f}},  // WET
    {{10.16f, 61.60f}, {4.96f, 71.00f}, {15.16f, 71.00f}},  // SIZE
    {{8.10f, 47.60f}, {18.30f, 47.60f}, {25.90f, 47.60f}},  // IN LO CUT
    {{37.18f, 47.60f}, {47.38f, 47.60f}, {54.98f, 47.60f}},  // IN HI CUT
    {{30.48f, 61.60f}, {25.28f, 71.00f}, {35.48f, 71.00f}},  // DIFFUSION
    {{8.10f, 84.20f}, {18.30f, 84.20f}, {25.90f, 84.20f}},  // VERB LO CUT
    {{37.18f, 84.20f}, {47.38f, 84.20f}, {54.98f, 84.20f}},  // VERB HI CUT
    {{50.80f, 61.60f}, {45.60f, 71.00f}, {55.80f, 71.00f}},  // DECAY
    {{10.16f, 98.20f}, {4.96f, 107.60f}, {15.16f, 107.60f}},  // SPEED
    {{30.48f, 98.20f}, {25.28f, 107.60f}, {35.48f, 107.60f}},  // SHAPE
    {{50.80f, 98.20f}, {45.60f, 107.60f}, {55.80f, 107.60f}},  // DEPTH
};
static Vec cellKnob(int i)  { return Vec(kCellPos[i].k[0], kCellPos[i].k[1]); }
static Vec cellAtten(int i) { return Vec(kCellPos[i].a[0], kCellPos[i].a[1]); }
static Vec cellJack(int i)  { return Vec(kCellPos[i].j[0], kCellPos[i].j[1]); }

// Bend section: 9 x 4 grid of cells (knob, attenuverter, CV jack) in rank
// order, reading left-to-right, top-to-bottom. Knob size marks the tier.
static int tierOf(int r) { return r < 5 ? 0 : (r < 17 ? 1 : 2); }
static constexpr float kBendColW = 16.f;
static constexpr float kBendX0 = kSplitX + 1.66f;
static constexpr float kBendRowH = 26.5f, kBendY0 = 11.7f;   // 2.8.5: rows 1.3 mm shorter, for the lock strip
// slot 0..35; slots 33-35 hold BEND AMOUNT, STOCK and GUARD
static Vec bendPos(int r) {
    const int col = r % 9, row = r / 9;
    return Vec(kBendX0 + kBendColW * 0.5f + kBendColW * col, kBendY0 + kBendRowH * row + 11.f);
}
static constexpr float kGuardDx = 5.6f;   // GUARD lamp, right of the SLEW title
static Vec bendAtten(int r) { Vec p = bendPos(r); return Vec(p.x - 4.3f, p.y + 11.f); }
static Vec bendJack(int r)  { Vec p = bendPos(r); return Vec(p.x + 3.9f, p.y + 11.f); }

// All panel text is outlined into res/rift/Rift.svg by tools/rift/make_panel.py.

// Photo background drawn underneath the SVG panel (Rack's SVG renderer can't
// show embedded raster images). The SVG keeps the frame, labels and ornaments.
// ---- Bend locks: a small latch with a bright red light (lit = locked) ----
struct LockRedLight : GrayModuleLightWidget {
    LockRedLight() {
        bgColor = nvgRGB(0x3a, 0x0e, 0x0b);              // dark red when unlocked, so the button stays visible
        addBaseColor(nvgRGB(0xff, 0x30, 0x20));          // brighter than Rack's stock red
    }
};
struct LockBezel : app::SvgSwitch {
    LockBezel() {
        momentary = false;
        latch = true;
        addFrame(Svg::load(asset::plugin(pluginInstance, "res/rift/LockBezel.svg")));
    }
};
using LockLatch = LightButton<LockBezel, SmallSimpleLight<LockRedLight>>;
static constexpr float kLockDx = 5.8f, kLockDy = -4.8f;   // upper right of each bend knob
// Lock strip along the bottom of the bend section: button, then its trigger jack
static constexpr float kLockStripY = 122.45f;
static constexpr float kLockBtnX[3] = {120.f, 150.f, 181.f};   // INVERT, RESET, RANDOM
static constexpr float kLockJackDx = 7.8f;

struct RiftWidget : ModuleWidget {
    int shownTheme = 0;

    // Swap the panel art when the module's theme changes (menu or patch load).
    void step() override {
        if (module) {
            const int t = clamp(static_cast<Rift*>(module)->theme, 0, kThemeCount - 1);
            if (t != shownTheme) {
                if (app::SvgPanel* panel = dynamic_cast<app::SvgPanel*>(getPanel())) {
                    std::shared_ptr<window::Svg> svg = window::Svg::load(asset::plugin(pluginInstance, kThemeFiles[t]));
                    if (svg) panel->setBackground(svg);   // a missing theme file leaves the current art in place
                }
                shownTheme = t;
            }
        }
        ModuleWidget::step();
    }

    RiftWidget(Rift* module) {
        setModule(module);
        setPanel(createPanel(asset::plugin(pluginInstance, "res/rift/Rift.svg")));
        // If the SVG is missing (Rack logs it and loads nothing), keep the module its proper width.
        if (box.size.x <= 0.f) box.size = Vec(RACK_GRID_WIDTH * 41, RACK_GRID_HEIGHT);
        {
            jingleengle::PanelImage* bg = new jingleengle::PanelImage;   // 1230 x 760 photo, mipmapped
            bg->box.size = box.size;
            bg->path = asset::plugin(pluginInstance, "res/rift/Rift-background.jpg");
            addChildBottom(bg);
        }

        addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, 0)));
        addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, 0)));
        addChild(createWidget<ScrewSilver>(Vec(RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));
        addChild(createWidget<ScrewSilver>(Vec(box.size.x - 2 * RACK_GRID_WIDTH, RACK_GRID_HEIGHT - RACK_GRID_WIDTH)));


        // ---- Plateau section ----
        addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(6.2f, kIoY)), module, Rift::LEFT_INPUT));
        addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(15.0f, kIoY)), module, Rift::RIGHT_INPUT));
        addParam(createParamCentered<RoundSmallBlackKnob>(mm2px(Vec(26.2f, kIoY)), module, Rift::PRE_DELAY_PARAM));
        addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(35.4f, kIoY)), module, Rift::PRE_DELAY_CV_INPUT));
        addOutput(createOutputCentered<DarkPJ301MPort>(mm2px(Vec(45.9f, kIoY)), module, Rift::LEFT_OUTPUT));
        addOutput(createOutputCentered<DarkPJ301MPort>(mm2px(Vec(54.7f, kIoY)), module, Rift::RIGHT_OUTPUT));
        // LIMIT lamp beside the OUT title
        addChild(createLightCentered<SmallLight<YellowLight>>(mm2px(Vec(56.9f, kIoY - 4.9f)), module, Rift::LIMIT_LIGHT));

        for (int i = 0; i < 12; ++i) {
            addParam(createParamCentered<RoundBlackKnob>(mm2px(cellKnob(i)), module, kCells[i].param));
            addParam(createParamCentered<Trimpot>(mm2px(cellAtten(i)), module, kCells[i].atten));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(cellJack(i)), module, kCells[i].input));
        }

        const float by = 120.4f;
        addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<WhiteLight>>>(mm2px(Vec(5.6f, by)), module, Rift::FREEZE_PARAM, Rift::FREEZE_LIGHT));
        addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(14.0f, by)), module, Rift::FREEZE_CV_INPUT));
        addParam(createLightParamCentered<VCVLightLatch<MediumSimpleLight<YellowLight>>>(mm2px(Vec(22.0f, by)), module, Rift::FREEZE_TOGGLE_PARAM, Rift::FREEZE_TOGGLE_LIGHT));
        addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<WhiteLight>>>(mm2px(Vec(29.8f, by)), module, Rift::CLEAR_PARAM, Rift::CLEAR_LIGHT));
        addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(37.8f, by)), module, Rift::CLEAR_CV_INPUT));
        addParam(createLightParamCentered<VCVLightLatch<MediumSimpleLight<GreenLight>>>(mm2px(Vec(46.0f, by)), module, Rift::TUNED_MODE_PARAM, Rift::TUNED_MODE_LIGHT));
        addParam(createLightParamCentered<VCVLightLatch<MediumSimpleLight<GreenLight>>>(mm2px(Vec(56.0f, by)), module, Rift::DIFFUSE_INPUT_PARAM, Rift::DIFFUSE_INPUT_LIGHT));

        // ---- Bend section, ordered by impact ----

        for (int r = 0; r < NUM_BENDS; ++r) {
            const int id = kImpactOrder[r];
            const Vec p = bendPos(r);
            const int tier = tierOf(r);
            const int pid = Rift::BEND_PARAM + id;
            if (tier == 0) addParam(createParamCentered<RoundLargeBlackKnob>(mm2px(p), module, pid));
            else if (tier == 1) addParam(createParamCentered<RoundBlackKnob>(mm2px(p), module, pid));
            else addParam(createParamCentered<RoundSmallBlackKnob>(mm2px(p), module, pid));
            addParam(createParamCentered<Trimpot>(mm2px(bendAtten(r)), module, Rift::BEND_CV_PARAM + id));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(bendJack(r)), module, Rift::BEND_CV_INPUT + id));
            addParam(createLightParamCentered<LockLatch>(mm2px(Vec(p.x + kLockDx, p.y + kLockDy)), module,
                                                         Rift::BEND_LOCK_PARAM + id, Rift::BEND_LOCK_LIGHT + id));
        }

        // Lock strip: INVERT, RESET, RANDOM, each with a trigger jack
        for (int k = 0; k < 3; ++k) {
            addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<LockRedLight>>>(
                mm2px(Vec(kLockBtnX[k], kLockStripY)), module, Rift::LOCK_INVERT_PARAM + k, Rift::LOCK_INVERT_LIGHT + k));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(kLockBtnX[k] + kLockJackDx, kLockStripY)), module,
                                                         Rift::LOCK_INVERT_TRIG_INPUT + k));
        }

        // Last three grid slots: BEND AMOUNT (+CV), STOCK reset, GUARD light
        {
            Vec p = bendPos(33);
            addParam(createParamCentered<RoundBlackKnob>(mm2px(p), module, Rift::BEND_AMOUNT_PARAM));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(bendJack(33)), module, Rift::BEND_AMOUNT_CV_INPUT));
            p = bendPos(34);
            // button on the left, trigger jack on the right, for each
            const Vec stockP(p.x - 3.7f, p.y - 1.f), randP(p.x - 3.7f, p.y + 11.f);   // RANDOM on the jack row (2.8.5)
            addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<RedLight>>>(mm2px(stockP), module, Rift::BEND_RESET_PARAM, Rift::BEND_RESET_LIGHT));
            addParam(createLightParamCentered<VCVLightButton<MediumSimpleLight<BlueLight>>>(mm2px(randP), module, Rift::BEND_RANDOM_PARAM, Rift::BEND_RANDOM_LIGHT));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(p.x + 3.3f, p.y - 1.f)), module, Rift::BEND_RESET_TRIG_INPUT));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(Vec(p.x + 3.3f, p.y + 11.f)), module, Rift::BEND_RANDOM_TRIG_INPUT));
            p = bendPos(35);
            // SLEW laid out like a bend cell: knob, attenuverter, CV jack
            addParam(createParamCentered<RoundBlackKnob>(mm2px(p), module, Rift::BEND_SLEW_PARAM));
            addParam(createParamCentered<Trimpot>(mm2px(bendAtten(35)), module, Rift::BEND_SLEW_CV_PARAM));
            addInput(createInputCentered<DarkPJ301MPort>(mm2px(bendJack(35)), module, Rift::BEND_SLEW_CV_INPUT));
            // GUARD lamp sits beside the SLEW title
            const Vec gP(p.x + kGuardDx, p.y - 7.4f);
            addChild(createLightCentered<MediumLight<RedLight>>(mm2px(gP), module, Rift::GUARD_LIGHT));
        }

    }

    void appendContextMenu(Menu* menu) override {
        Rift* module = getModule<Rift>();
        menu->addChild(new MenuSeparator);
        menu->addChild(createIndexPtrSubmenuItem("Panel theme",
            std::vector<std::string>(kThemeNames, kThemeNames + kThemeCount), &module->theme));

        menu->addChild(new MenuSeparator);
        menu->addChild(createMenuLabel("Bends"));
        menu->addChild(createMenuItem("Reset all bends to stock Plateau", "", [=]() { module->resetBends(); }));
        menu->addChild(createMenuItem("Randomize bends only (within safe limits)", "", [=]() { module->randomizeBends(); }));
        menu->addChild(createMenuItem("Invert locks", "", [=]() { module->invertLocks(); }));
        menu->addChild(createMenuItem("Reset locks (unlock all)", "", [=]() { module->resetLocks(); }));
        menu->addChild(createMenuItem("Randomize locks", "", [=]() { module->randomizeLocks(); }));
        menu->addChild(createBoolPtrMenuItem("Runaway guard", "", &module->reverb.runawayGuard));

        menu->addChild(new MenuSeparator);
        menu->addChild(createMenuLabel("Output"));
        menu->addChild(createBoolPtrMenuItem("Output limiter", "", &module->limiterOn));
        menu->addChild(createIndexPtrSubmenuItem("Limiter ceiling", {"5 V", "8 V", "10 V"}, &module->limiterCeilingIdx));

        menu->addChild(new MenuSeparator);
        menu->addChild(createSubmenuItem("Patches from older versions", "", [](Menu* sub) {
            sub->addChild(createMenuLabel("Fixed copies are saved beside the original."));
            sub->addChild(createMenuItem("Fix a patch made with the separate Rift or Fractolian plugins…", "", [] { jingleengle::convertPatchFile(false); }));
            sub->addChild(createMenuItem("Make a copy for the separate plugins (Rift, Fractolian 2.6.5)…", "", [] { jingleengle::convertPatchFile(true); }));
        }));

        menu->addChild(new MenuSeparator);
        menu->addChild(createMenuLabel("Plateau options"));
        menu->addChild(createIndexPtrSubmenuItem("Pre-delay CV sensitivity", {"Normal (1x)", "Low (0.5x)"}, &module->preDelayCVSensState));
        menu->addChild(createIndexPtrSubmenuItem("Input sensitivity", {"0 dB", "-18 dB"}, &module->inputSensitivityState));
        menu->addChild(createBoolPtrMenuItem("Output saturation", "", &module->softDriveOutput));
    }
};

constexpr float Rift::kCeilings[3];   // C++11: out-of-class definition for odr-use

Model* modelRift = createModel<Rift, RiftWidget>("Rift");
