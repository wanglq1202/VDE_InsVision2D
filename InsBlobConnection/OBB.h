#ifndef OBB_H_
#define OBB_H_
#include<opencv2/opencv.hpp>
#include <ctime>
#include <opencv2\highgui\highgui.hpp>  
#include <tuple>
#include <vector>

#include "Vec2.h"
using namespace std;


struct Matrix2D {
  double xx{};
  double xy{};
  double yx{};
  double yy{};
};


class OBB {
public:
	OBB() {};
	OBB(std::vector<cv::Point> input_pts)
		: vertices{ std::move(input_pts) }, got_obb{ false } {};

	void calcOBB(vector<cv::Point2d>& points);

	void setVertices(vector<cv::Point> &input_pts);

private:
	std::vector<cv::Point> vertices;
	bool got_obb;
	cv::Point2d p1;
	cv::Point2d p2;
	cv::Point2d p3;
	cv::Point2d p4;

	//! Computes the Covariance matrix from all points.
	static Matrix2D calcCovMatrix(const std::vector<cv::Point> &input_pts);

	//! Calculate the Eigenvectors of the Covariance matrix.
	void calcEigenVec(const Matrix2D &matrix, Vec2& eigen_vec1, Vec2& eigen_vec2);
	//! Calculate the maximum and minimum of the extents of the OBB.
	void calcMaxMinExtPts(const std::vector<cv::Point> &points,
		const Vec2 &eigen_vec, cv::Point2d& minpoint, cv::Point2d& maxpoint);

};
#endif  // OBB_H_
