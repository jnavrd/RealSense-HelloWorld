#ifndef PROYECTO0_DEPTH_PROCESSING_H
#define PROYECTO0_DEPTH_PROCESSING_H

#include <librealsense2/rs.hpp>
#include <opencv2/opencv.hpp>

cv::Mat depth_frame_to_grayscale(const rs2::depth_frame& depth, float depth_scale);
cv::Mat to__pink_colormap(const rs2::depth_frame& depth, cv::Mat grayscale_img);

#endif //PROYECTO0_DEPTH_PROCESSING_H
