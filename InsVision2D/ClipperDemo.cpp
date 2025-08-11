#include "pch.h"
#include "clipperdemo.h"
#include <iostream>
#include <opencv2/opencv.hpp>
#include "opencv2/highgui/highgui.hpp"
#include "opencv2/imgproc/imgproc.hpp"

using namespace std;
using namespace ClipperLib;




//【1】测试demo：回字上半部分和下半部分，两半部分进行合并
//void polygon_with_hole_merge_test()
//{
//	//
//	Path path1_outer;
//	Path path1_inner;
//	{
//		int outer[] = { -2, -2, 2, -2, 2, 2, -2, 2 };
//		int inner[] = { -1, -1, 1, -1, 1, 1, -1, 1 };
//		transform_array_to_path(outer, sizeof(outer) / sizeof(outer[0]), path1_outer);
//		transform_array_to_path(inner, sizeof(inner) / sizeof(inner[0]), path1_inner);
//	}
//	Path path2;
//	{
//		int outer[] = { 2, 2, 3, 2, 3, -2, 2, -2 };
//		transform_array_to_path(outer, sizeof(outer) / sizeof(outer[0]), path2);
//	}
//	//
//	Paths sub_poly;
//	sub_poly.push_back(path1_outer);
//	sub_poly.push_back(path1_inner);
//	//
//	Clipper union_worker;
//	union_worker.AddPaths(sub_poly, ptSubject, true);
//	union_worker.AddPath(path2, ptClip, true);
//	//
//	Paths solution;
//	union_worker.Execute(ClipperLib::ctUnion, solution, pftEvenOdd, pftEvenOdd);
//	//
//	for (int k = 0; k < solution.size(); k++){
//		Path& path = solution[k];
//		printf("[ %dth ] : ", k + 1);
//		for (int t = 0; t < path.size(); t++){
//			cout << path[t].X << "," << path[t].Y << " ";
//		} printf("\n");
//	}
//}
//







//【2】数组转path
void transform_array_to_path(int* arr, int size, ClipperLib::Path& path, int scale = 1) {
	for (int i = 0; i < size; i += 2)
	{
		path.push_back(ClipperLib::IntPoint(arr[i] * scale, arr[i + 1] * scale));
	}
}




//【3】
void transform_contour_to_path(vector<cv::Point> contour, ClipperLib::Path& path, int scale = 1) {
	for (int i = 0; i < contour.size(); i++) {
		path.push_back(ClipperLib::IntPoint(contour[i].x * scale, contour[i].y * scale));
	}
}

void transform_contour_to_path_d(vector<cv::Point2f> contour, ClipperLib::Path& path, int scale = 1) {
	for (int i = 0; i < contour.size(); i++) {
		path.push_back(ClipperLib::IntPoint(contour[i].x * scale, contour[i].y * scale));
	}
}


//【4】contours转paths
void transform_contours_to_paths(vector<vector<cv::Point>> contours, ClipperLib::Paths& solution, int scale = 1) {
	ClipperLib::Path path;
	solution.clear();
	for (int i = 0; i < contours.size(); i++) {
		path.clear();
		for (int j = 0; j < contours[i].size(); j++) {
			path.push_back(ClipperLib::IntPoint(contours[i][j].x * scale, contours[i][j].y * scale));
		}
		solution.push_back(path);
	}
}





//【5】Paths转contours
void transform_paths_to_points(ClipperLib::Paths solution, vector<vector<cv::Point>>& contours, int scale = 1) {
	contours.clear();
	cv::Point p;
	for (int k = 0; k < solution.size(); k++)
	{
		vector<cv::Point> contour;
		ClipperLib::Path& path = solution[k];
		for (int t = 0; t < path.size(); t++)
		{
			p.x = path[t].X;
			p.y = path[t].Y;
			contour.push_back(p);
		}
		contours.push_back(contour);
	}
}





	//【6】path转contour
void transform_path_to_points(ClipperLib::Path path, vector<cv::Point>& contour, int scale = 1) {
		contour.clear();
		cv::Point p;
		for (int t = 0; t < path.size(); t++)
		{
			p.x = path[t].X;
			p.y = path[t].Y;
			contour.push_back(p);
		}
}





