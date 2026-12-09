#ifndef _CV_FRACTAL_HPP
#define _CV_FRACTAL_HPP
#include <algorithm>
#include <array>
#include <cmath>
#include <complex>
#include <cstddef>
#include <iostream>
#include <mdspan>
#include <opencv2/opencv.hpp>
#include <thread>
#include <vector>

namespace cv_fract {
    template <typename F> void UseMultipleThreads(cv::Mat &frame, const int &cores, F func) {
        if (frame.rows <= 0)
            return;

        const int workers = std::clamp(cores, 1, frame.rows);
        const int rows_per_worker = frame.rows / workers;
        const int extra_rows = frame.rows % workers;
        std::vector<std::jthread> threads;
        threads.reserve(workers);
        int offset = 0;
        for (int i = 0; i < workers; ++i) {
            const int size = rows_per_worker + (i < extra_rows);
            threads.emplace_back(func, &frame, offset, frame.cols, size);
            offset += size;
        }
    }
    class CV_Fractal {
      public:
        CV_Fractal() = default;
        CV_Fractal(const double &center_real_, const double &center_imag_, const double &zoom, const int &iterations_, const int &thread_count_) {
            initParameters(center_real_, center_imag_, zoom, iterations_, thread_count_);
        }
        void initParameters(const double &center_real_, const double &center_imag_, const double &zoom, const int &iterations_, const int &thread_count_) {
            center_real = center_real_;
            center_imag = center_imag_;
            zoom_ = zoom;
            iterations = iterations_;
            tc = thread_count_;
            if (iterations > 0)
                MAX_ITER = iterations;
            else
                std::cerr << "Error invalid iterations\n";
        }

        void setZoom(const double &z) { zoom_ = z; }

        void draw(cv::Mat &frame) {
            const double aspect_ratio = static_cast<double>(frame.cols) / frame.rows;
            const double range_real = 4.0 / zoom_;
            const double range_imag = range_real / aspect_ratio;
            const double start = center_real - range_real / 2;
            const double end = center_real + range_real / 2;
            const double im_start = center_imag - range_imag / 2;
            const double im_end = center_imag + range_imag / 2;
            DrawFractal(frame, start, end, im_start, im_end, tc);
        }
        void draw_s(cv::Mat &frame) {
            const double aspect_ratio = static_cast<double>(frame.cols) / frame.rows;
            const double range_real = 4.0 / zoom_;
            const double range_imag = range_real / aspect_ratio;
            const double start = center_real - range_real / 2;
            const double end = center_real + range_real / 2;
            const double im_start = center_imag - range_imag / 2;
            const double im_end = center_imag + range_imag / 2;
            DrawFractal(frame, start, end, im_start, im_end);
        }

      private:
        double center_real, center_imag;
        double zoom_;
        int iterations;
        int tc;
        int MAX_ITER = 80;

        static cv::Vec3b colorForEscape(double smooth_iterations) {
            // OpenCV stores colors as blue, green, red. The final stop closes the gradient.
            static const std::array<cv::Vec3b, 7> palette{{
                {28, 10, 4}, {118, 48, 12}, {220, 135, 40}, {255, 245, 228},
                {53, 174, 255}, {20, 53, 143}, {28, 10, 4},
            }};
            const double cycles = std::log2(1.0 + std::max(0.0, smooth_iterations)) / 8.0;
            const double position = (cycles - std::floor(cycles)) * (palette.size() - 1);
            const auto stop = static_cast<std::size_t>(position);
            const double fraction = position - stop;
            cv::Vec3b color;
            for (int channel = 0; channel < 3; ++channel) {
                color[channel] = cv::saturate_cast<unsigned char>(
                    std::lerp(double(palette[stop][channel]), double(palette[stop + 1][channel]), fraction));
            }
            return color;
        }

        cv::Vec3b pixelColor(int width, int height, int col, int row, double start, double end, double im_start, double im_end) const {
            const double w = (col + 0.5) / width;
            const double h = (row + 0.5) / height;
            const std::complex<double> c(start + w * (end - start), im_start + h * (im_end - im_start));
            std::complex<double> z{};
            for (int n = 0; n < MAX_ITER; ++n) {
                z = z * z + c;
                double magnitude_squared = std::norm(z);
                if (magnitude_squared > 4.0) {
                    double escape_iterations = n + 1.0;
                    // A couple of steps past escape reduce seams between iteration bands.
                    for (int extra = 0; extra < 2 && magnitude_squared < 256.0; ++extra) {
                        z = z * z + c;
                        magnitude_squared = std::norm(z);
                        ++escape_iterations;
                    }
                    const double smooth_iterations = escape_iterations + 1.0 - std::log2(0.5 * std::log(magnitude_squared));
                    return colorForEscape(smooth_iterations);
                }
            }
            return cv::Vec3b(0, 0, 0);
        }
        void DrawFractal(cv::Mat &frame, double start, double end, double im_start, double im_end, int thread_count = 1) {
            if (frame.empty())
                return;
            CV_Assert(frame.dims == 2 && frame.type() == CV_8UC3);
            const int height = frame.rows;
            const int width = frame.cols;
            using ImageExtents = std::extents<std::size_t, std::dynamic_extent, std::dynamic_extent, 3>;
            const std::layout_stride::mapping mapping(
                ImageExtents(height, width), std::array<std::size_t, 3>{frame.step[0], frame.step[1], 1});
            const std::mdspan grid(frame.ptr<unsigned char>(), mapping);
            const auto draw_rows = [&](cv::Mat *, int first_row, int cols, int row_count) {
                for (int row = first_row; row < first_row + row_count; ++row) {
                    for (int col = 0; col < cols; ++col) {
                        const cv::Vec3b color = pixelColor(width, height, col, row, start, end, im_start, im_end);
                        for (int channel = 0; channel < 3; ++channel)
                            grid[row, col, channel] = color[channel];
                    }
                }
            };
            if (thread_count <= 1 || height == 1)
                draw_rows(&frame, 0, width, height);
            else
                UseMultipleThreads(frame, thread_count, draw_rows);
        }
    };
} // namespace cv_fract

#endif
