# RealSense Depth Visualization - Hello World

Basic depth camera visualization using Intel RealSense D435i/D415 cameras with C++ and OpenCV

## Hardware

- Intel RealSense D435i
- Intel RealSense D415

### Main Components

- `configure_pipeline()`: Sets up RealSense camera streams
- `normalize_depth_value()`: Maps depth distance to grayscale intensity
- `depth_frame_to_grayscale()`: Converts depth frame to OpenCV Mat
- `to_pink_colormap()`: Applies color mapping for visualization


## Learning Resources

- [Intel RealSense SDK Documentation](https://dev.intelrealsense.com/docs)
- [OpenCV Color Maps](https://docs.opencv.org/4.x/d3/d50/group__imgproc__colormap.html)
- [LearnOpenCV Tutorials](https://learnopencv.com/)


**Goal:** Learn graphics programming fundamentals with real depth sensor data, progressing toward shader development and real-time rendering techniques.