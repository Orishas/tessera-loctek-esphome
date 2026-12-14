#!/bin/sh
# Host tests of the model and the icons' resampling (no LVGL, no Tessera): sh tests/run.sh
set -e
cd "$(dirname "$0")/.."
c++ -std=c++17 -Wall -Werror -I components/loctek_esp tests/test_model.cpp tests/test_icon.cpp tests/test_target.cpp \
  components/loctek_esp/model.cpp components/loctek_esp/icon.cpp -o tests/run
tests/run
