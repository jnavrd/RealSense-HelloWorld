#include "realsense_pipeline.h"
#include "config.h"

#include <iostream>
#include <librealsense2/rs.hpp>
#include <opencv2/opencv.hpp>

rs2::pipeline configure_pipeline(const std::string& serial_number) //init stream color and depth
{
    rs2::config cfg;

    cfg.enable_device(serial_number);
    cfg.enable_stream(RS2_STREAM_COLOR, STREAM_WIDTH, STREAM_HEIGHT, RS2_FORMAT_BGR8, STREAM_FPS); //color, 640x480, formato BGR (como OpenCV), 30fps
    cfg.enable_stream(RS2_STREAM_DEPTH, STREAM_WIDTH, STREAM_HEIGHT, RS2_FORMAT_ANY, STREAM_FPS); //depth, 640x480, formato any (elige librealsense), 30fps

    rs2::pipeline pipe;
    pipe.start(cfg);

    return pipe;
}

float get_depth_scale(const rs2::pipeline& pipe)
{
    auto profile = pipe.get_active_profile();
    auto device = profile.get_device();
    auto sensor = device.first<rs2::depth_sensor>();
    return sensor.get_depth_scale(); // en metros por unidad
}

uint8_t normalize_depth(float depth_value)
{

    if (depth_value <= MIN_RANGE)
        return 0;
    if (depth_value >= MAX_RANGE)
        return 255;

    float normalized =
            (depth_value - MIN_RANGE) / (MAX_RANGE - MIN_RANGE); //normalizar a 0-1

    return static_cast<uint8_t>(std::clamp(normalized, 0.0f, 1.0f) * 255.0f);
}

