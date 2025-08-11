#pragma once
#include <opencv2/opencv.hpp>
#include "opencv2/imgproc/imgproc.hpp"
#include "opencv2/highgui/highgui.hpp"
#include "clipper.h"

using namespace std;
using namespace ClipperLib;


//【1】clipper类的类型转换函数
void transform_array_to_path(int* arr, int size, ClipperLib::Path& path, int scale);
void transform_contour_to_path(vector<cv::Point> contour, ClipperLib::Path& path, int scale);
void transform_contours_to_paths(vector<vector<cv::Point>> contours, ClipperLib::Paths& solution, int scale);
void transform_paths_to_points(ClipperLib::Paths solution, vector<vector<cv::Point>>& contours, int scale);
void transform_path_to_points(ClipperLib::Path path, vector<cv::Point>& contour, int scale);
void transform_contour_to_path_d(vector<cv::Point2f> contour, ClipperLib::Path& path, int scale);
//【2】clipperdemo
void polygon_with_hole_merge_test();