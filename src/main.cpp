#include <iostream>
#include "realsense_pipeline.h"
#include "depth_processing.h"
#include "config.h"

int main() {

    rs2::frameset frames1, frames2;
    rs2::frame color1, color2;
    rs2::depth_frame depth = rs2::depth_frame(rs2::frame());

    try {
        //initialize pipelines
        rs2::pipeline pipe_d435i = configure_pipeline(SERIAL_D435I);
        rs2::pipeline pipe_d415 = configure_pipeline(SERIAL_D415);

        while (true)
        {
            //depth in grayscale stream
            frames1 = pipe_d435i.wait_for_frames();
            depth = frames1.get_depth_frame();

            //color stream
            frames2 = pipe_d415.wait_for_frames();
            color1 = frames2.get_color_frame();

            if(!depth)
            {
                std::cerr << "No depth frame \n";
                continue;
            }
            if(!color1)
            {
                std::cerr << "No color frame \n";
                continue;
            }

            float depth_scale = get_depth_scale(pipe_d435i);

            cv::Mat grayscale_img = depth_frame_to_grayscale(depth, depth_scale);    //normalize to grayscale
            //cv::Mat color_img(STREAM_HEIGHT, STREAM_WIDTH, CV_8UC3, (void*)color1.get_data());

            cv::Mat colormap_img = to__pink_colormap(depth, grayscale_img);

            //visualize imgs
            //cv::imshow("Depth grayscale", grayscale_img);
            //cv::imshow("WINDOW Color 435i", color_img);
            cv::imshow("Depth colormap", colormap_img);

            if(cv::waitKey(1) == 'q') break; //break si se presiona q
        }

        cv::destroyAllWindows();

    } catch (const rs2::error& e) {
        std::cerr << "RealSense Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    return 0;
}
