#!/bin/sh
# Checks that a missing, empty or corrupt panel photo never throws out of draw().
set -e
cd "$(dirname "$0")"
tmp=$(mktemp -d)
cp ../../../src/shared/PanelImage.hpp "$tmp/"
cp rack_stub.hpp "$tmp/plugin.hpp"
cp panel_image_test.cpp "$tmp/"
cd "$tmp" && ${CXX:-g++} -std=c++11 -Wall -I. panel_image_test.cpp -o t && ./t
