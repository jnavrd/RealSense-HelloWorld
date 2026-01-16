#ifndef PROYECTO0_CONFIG_H
#define PROYECTO0_CONFIG_H

#include <iostream>

constexpr int STREAM_WIDTH = 640;
constexpr int STREAM_HEIGHT = 480;
constexpr int STREAM_FPS = 30;

constexpr float MIN_RANGE = 0.1f; //100 mm
constexpr float MAX_RANGE = 0.6f; //600 mm

const std::string SERIAL_D435I = "841612071255";
const std::string SERIAL_D415 = "844612060543";

#endif //PROYECTO0_CONFIG_H
