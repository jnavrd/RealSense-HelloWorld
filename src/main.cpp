#include <iostream>
#include <librealsense2/rs.hpp>
#include <opencv2/opencv.hpp>

constexpr int STREAM_WIDTH = 640;
constexpr int STREAM_HEIGHT = 480;
constexpr int STREAM_FPS = 30;

constexpr int MIN_RANGE = 300;
constexpr int MAX_RANGE = 3000;

const std::string SERIAL_D435I = "841612071255";
const std::string SERIAL_D415 = "844612060543";

uint8_t normalize_depth(float depth_value)
{
    if(depth_value <= 0)
        return 0;
    else if(depth_value > MAX_RANGE)
        return 255;

    float normalized = static_cast<float>(depth_value - MIN_RANGE) / (MAX_RANGE - MIN_RANGE);  //casteo estatico: en tiempo de compilacion
    normalized = std::clamp(normalized, 0.0f, 1.0f);

    return static_cast<uint8_t>(normalized * 255);
}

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

cv::Mat depth_frame_to_grayscale(const rs2::depth_frame& depth)
{
    const int width = depth.get_width();
    const int height = depth.get_height();
    int index;

    uint16_t depth_value, depth_normalized;
    const auto* depth_data = (const uint16_t*)depth.get_data();

    //initialize img
    cv::Mat output_img(height, width, CV_8UC1); //CV_8UC1: 8 bits unsigned, 1 canal = grayscale

    for(int i = 0; i < height; i++) //rows
    {
        for(int j = 0; j < width; j++) //columns
        {
            index = i * width + j;
            depth_value = depth_data[index];

            output_img.at<uint8_t>(i, j) = normalize_depth(depth_value);
        }
    }

    return output_img;
}

int main() {

    rs2::frameset frames1, frames2;
    rs2::frame color1, color2;
    rs2::depth_frame depth = rs2::depth_frame(rs2::frame());

    try {
        //initialize pipelines
        rs2::pipeline pipe_d435i = configure_pipeline(SERIAL_D435I);
        //rs2::pipeline pipe_d415 = configure_pipeline(SERIAL_D415);

        while (true)
        {
            frames1 = pipe_d435i.wait_for_frames();
            depth = frames1.get_depth_frame();

            if(!depth)
            {
                std::cerr << "No depth frame \n";
                continue;
            }

            //initialize img
            cv::Mat depth_img = depth_frame_to_grayscale(depth);

            //visualize img
            cv::imshow("Depth grayscale", depth_img);

            if(cv::waitKey(1) == 'q') break; //break si se presiona q
        }
        cv::destroyAllWindows();

        return 0;
    } catch (const rs2::error& e) {
        std::cerr << "RealSense Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        return EXIT_FAILURE;
    }

    /*cfg1.enable_device(serial_D435I);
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
    }*/

}
