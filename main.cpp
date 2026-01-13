#include <iostream>
#include <librealsense2/rs.hpp>
#include <opencv2/opencv.hpp>

int main() {
    rs2::context ctx;
    rs2::pipeline pipe1, pipe2;
    rs2::config cfg1, cfg2;
    rs2::frameset frames1, frames2;
    rs2::frame color1, color2;
    rs2::frame depth;
    std::string serial_D435I = "841612071255";
    std::string serial_D415 = "844612060543";

// especificar que streams (color, depth, infrarojo..) se van a usar
    cfg1.enable_device(serial_D435I);
    cfg1.enable_stream(RS2_STREAM_COLOR, 640, 480, RS2_FORMAT_BGR8, 30); //color, 640x480, formato BGR (como OpenCV), 30fps
    cfg1.enable_stream(RS2_STREAM_DEPTH, 640, 480, RS2_FORMAT_ANY, 30); //depth, 640x480, formato any (elige librealsense), 30fps

    cfg2.enable_device(serial_D415);
    cfg2.enable_stream(RS2_STREAM_COLOR, 640, 480, RS2_FORMAT_BGR8, 30); //color, 640x480, formato BGR (como OpenCV), 30fps
    cfg2.enable_stream(RS2_STREAM_DEPTH, 640, 480, RS2_FORMAT_ANY, 30); //depth, 640x480, formato any (elige librealsense), 30fps

    pipe1.start(cfg1);
    pipe2.start(cfg2);

    //data = frames.get_data();

    while(true) {
        frames1 = pipe1.wait_for_frames();
        color1 = frames1.get_color_frame();
        //depth = frames.get_depth_frame();

        frames2 = pipe2.wait_for_frames();
        color2 = frames2.get_color_frame();

        // Crear Mat apuntando a los datos del frame actual
        cv::Mat img1(frames1.get_color_frame().get_height(), frames1.get_color_frame().get_width(), CV_8UC3, (void*)color1.get_data());
        cv::Mat img2(frames2.get_color_frame().get_height(), frames2.get_color_frame().get_width(), CV_8UC3, (void*)color2.get_data());

        cv::imshow("WINDOW Color 435i", img1);
        cv::imshow("WINDOW Color 415", img2);

        if(cv::waitKey(1) == 'q') break; //break si se presiona q
    }

    auto devices = ctx.query_devices();
    for (auto&& dev : devices) {
        std::cout << "Serial: " << dev.get_info(RS2_CAMERA_INFO_SERIAL_NUMBER) << std::endl;
        std::cout << "Nombre: " << dev.get_info(RS2_CAMERA_INFO_NAME) << std::endl;
    }
    return 0;
}
