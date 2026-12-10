# JingleEngle: every JingleEngle module for VCV Rack 2 in one plugin.
# Build using the official Rack 2 SDK. Example:
# make RACK_DIR=/absolute/path/to/Rack-SDK -j2
RACK_DIR ?= ../Rack-SDK
# Each module lives in its own folder under src/ (src/fractolian, src/rift, ...);
# src/shared holds code used by several modules. Every .cpp file up to two
# folders deep is built, so a new module folder needs no change here.
# See docs/adding-a-module.md.
SOURCES += $(wildcard src/*.cpp src/*/*.cpp src/*/*/*.cpp)
FLAGS += -Isrc
DISTRIBUTABLES += res LICENSE
include $(RACK_DIR)/plugin.mk
# Preserve finite-input checks and the original DSP math; do not use fast-math.
FLAGS += -fno-fast-math -ffp-contract=off -pthread
CXXFLAGS += -std=c++11
LDFLAGS += -pthread

ifdef ARCH_WIN
LDFLAGS += -static-libgcc -Wl,-Bstatic -lwinpthread -Wl,-Bdynamic
endif
