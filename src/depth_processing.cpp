#include "depth_processing.h"
#include "realsense_pipeline.h"

cv::Mat depth_frame_to_grayscale(const rs2::depth_frame& depth, float depth_scale)
{
    const int width = depth.get_width();
    const int height = depth.get_height();

    const auto* depth_data = (const uint16_t*)depth.get_data(); //dato raw del sensor en mts

    //initialize img
    cv::Mat grayscale_img(height, width, CV_8UC1); //CV_8UC1: 8 bits unsigned, 1 canal = grayscale

    for(int i = 0; i < height; i++) //rows
    {
        auto* row_ptr = grayscale_img.ptr<uint8_t>(i); //puntero al inicio de fila. template tiene que coincidir con tipo de img. (uint8_t para grayscale uint16_t para color)
        const uint16_t* depth_row = depth_data + i*width; //salta i filas

        for(int j = 0; j < width; j++) //columns
        {
            float depth_value = depth_row[j]*depth_scale; //depth_row[j] = depth_row + j

            row_ptr[j] = normalize_depth(depth_value); //normalizar el pixel
        }
    }
    return grayscale_img;
}

cv::Mat to__pink_colormap(const rs2::depth_frame& depth, cv::Mat grayscale_img)
{
    const int width = depth.get_width();
    const int height = depth.get_height();

    //initialize img
    cv::Mat colormap_img(height, width, CV_8UC3);

    cv::applyColorMap(grayscale_img, colormap_img, cv::COLORMAP_PINK);

    return colormap_img;
}