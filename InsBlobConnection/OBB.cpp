#include "pch.h"
#include "OBB.h"
#include <cmath>
#include <iostream>
#include <limits>
#include <vector>
#define maxdouble std::numeric_limits<double>::max()
#define mindouble std::numeric_limits<double>::min()

Matrix2D OBB::calcCovMatrix(const std::vector<cv::Point> &input_pts) {
	Matrix2D cov_matrix;

	int n = input_pts.size();
	double x_mean = 0;
	double y_mean = 0;

	for (const auto &point : input_pts) {
		x_mean += point.x;
		y_mean += point.y;
	}
	x_mean = x_mean / n;
	y_mean = y_mean / n;

	for (const auto &point : input_pts) {
		cov_matrix.xy += (point.x - x_mean) * (point.y - y_mean);
		cov_matrix.xx += (point.x - x_mean) * (point.x - x_mean);
		cov_matrix.yy += (point.y - y_mean) * (point.y - y_mean);
	}

	cov_matrix.xy = cov_matrix.xy / n;
	cov_matrix.yx = cov_matrix.xy;
	cov_matrix.xx = cov_matrix.xx / n;
	cov_matrix.yy = cov_matrix.yy / n;

	return cov_matrix;
}

void OBB::calcEigenVec(const Matrix2D &matrix, Vec2& eigen_vec1, Vec2& eigen_vec2) {
	// https://www.youtube.com/watch?v=e50Bj7jn9IQ
	auto p = (matrix.xx * matrix.yy) - (matrix.xy * matrix.yx);
	auto m = (matrix.xx + matrix.yy) / 2;
	auto eigen_value_x1 = m + std::sqrt(std::pow(m, 2) - p);
	auto eigen_value_x2 = m - std::sqrt(std::pow(m, 2) - p);

	Matrix2D eigenMatrix1 = matrix;
	Matrix2D eigenMatrix2 = matrix;
	eigenMatrix1.xx = eigenMatrix1.xx - eigen_value_x1;

	eigenMatrix2.xx = eigenMatrix2.xx - eigen_value_x2;

	eigen_vec1 = Vec2{ -eigenMatrix1.xy, eigenMatrix1.xx };
	eigen_vec2 = Vec2{ eigenMatrix2.xy, -eigenMatrix2.xx };

	eigen_vec1.length();
	eigen_vec2.length();

	return;
}

void OBB::calcMaxMinExtPts(const std::vector<cv::Point> &points,
	const Vec2 &eigen_vec,
	cv::Point2d& minpoint,
	cv::Point2d& maxpoint) {
	Vec2 min_ext{ maxdouble,maxdouble };
	Vec2 max_ext{ mindouble,mindouble };
	Vec2 tmp{ 0.0, 0.0 };
	double scalar_proj;

	for (const cv::Point &point : points) {
		scalar_proj = eigen_vec.scalar_projection({ (double)point.x,(double)point.y });
		tmp.x = scalar_proj * eigen_vec.x / eigen_vec.len;
		tmp.y = scalar_proj * eigen_vec.y / eigen_vec.len;

		min_ext.min_Vec2(tmp);
		max_ext.max_Vec2(tmp);
	}

	minpoint.x = min_ext.x;
	minpoint.y = min_ext.y;
	maxpoint.x = max_ext.x;
	maxpoint.y = max_ext.y;
	return;
}

void OBB::calcOBB(vector<cv::Point2d>& points) {
	Vec2 eigen_v1, eigen_v2;
	cv::Point2d pc1_max_pnt, pc1_min_pnt, pc2_max_pnt, pc2_min_pnt;
	//
	auto matrix = calcCovMatrix(vertices);
	if (abs(matrix.xy) < 1e-10) {
		cv::Rect2d r = boundingRect(vertices);
		p1 = { r.x,r.y };
		p2 = { r.x,r.y + r.height  };
		p3 = { r.x + r.width,r.y };
		p4 = { r.x + r.width ,r.y + r.height };
	}
	else {
		calcEigenVec(matrix, eigen_v1, eigen_v2);
		calcMaxMinExtPts(vertices, eigen_v1, pc1_min_pnt, pc1_max_pnt);
		calcMaxMinExtPts(vertices, eigen_v2, pc2_min_pnt, pc2_max_pnt);
		//
		p1 = pc1_max_pnt + pc2_min_pnt;
		p2 = pc1_max_pnt + pc2_max_pnt;
		p3 = pc1_min_pnt + pc2_min_pnt;
		p4 = pc1_min_pnt + pc2_max_pnt;
	}
	points = { p1,p2,p3,p4 };
	//
	//cv::Mat display = imread("test.bmp", 1);
	//DrawCross(display, p1, 15, 45, cv::Scalar(0, 50, 0));
	//DrawCross(display, p2, 15, 45, cv::Scalar(0, 100, 0));
	//DrawCross(display, p3, 15, 45, cv::Scalar(0, 150, 0));
	//DrawCross(display, p4, 15, 45, cv::Scalar(0, 200, 0));
	//
	return;


}



void OBB::setVertices(std::vector<cv::Point> &input_pts) {
	vertices = input_pts;
}
