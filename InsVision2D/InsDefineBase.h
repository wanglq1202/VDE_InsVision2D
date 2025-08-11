#pragma once 
#include "stdlib.h"
//#include <opencv2/opencv.hpp>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include <iostream>
#include <vector>
#include <math.h>
#include <complex>
#include "clipper.h"
#include "clipperdemo.h"
//



#define RAD2DEG(x) ((x)*180./3.1415926)  //弧度转角度 
#define DEG2RAD(x) ((x)*3.1415926/180.)  //角度转弧度
#define PI 3.1415926535897929
#define halfPI 3.1415926535897929/2
#define twoPI 3.1415926535897929*2
#define PIHigh 3.141592653589794

#define OUT
#define IN
typedef cv::Point2f Vect;


using namespace std;



static double normalizeAngle(double angle) {
	//while (angle < -PI) {
	//	angle += twoPI;
	//}
	//while (angle > PI) {
	//	angle -= twoPI;
	//}
	//return angle;


	// //【2】测试版本--稳定版本
	//double pihigh = 3.141592653589794;
	//double pilow = 3.141592653589792;
	//double twopi = 3.141592653589793 * 2;
	//while (angle < -pihigh) {
	//	angle += twopi;
	//}
	//while (angle > pilow) {
	//	angle -= twopi;
	//}
	//return angle;



	//【3】测试版本
	double pihigh = 3.141592653589794;
	double pilow = 3.141592653589792;
	double twopi = 3.141592653589793 * 2;
	angle = std::fmod(angle, twopi);
	if (angle < -pihigh) {
		angle += twopi;
	}
	else if (angle > pilow) {
		angle -= twopi;
	}
	return angle;
}



////////////////////////////////c++内部2D图形
struct InsShape2D {
	virtual ~InsShape2D() = default;
};





struct InsLine : public InsShape2D 
{
public:
	cv::Point2d start = cv::Point2d(0, 0);
	double angle = 0;
public:
	InsLine() {
		start = cv::Point2d(0, 0);
		angle = 0;
	}
	InsLine(cv::Point2d start_, cv::Point2d end_) {
		start = start_;
		if (abs((start.x - end_.x)) < 1e-8) {
			angle = halfPI;
		}
		else {
			angle = normalizeAngle((float)atan2((start.y - end_.y), (start.x - end_.x)));
		}
	}
	InsLine(cv::Point2d start_, double _angle) {
		start = start_;
		angle = normalizeAngle(_angle);
	}
	InsLine(double start_x, double start_y, double _angle) {
		start = cv::Point2d(start_x, start_y);
		angle = normalizeAngle(_angle);
	}

	cv::Point2d getEnd() {
		if (abs(angle - halfPI) <1e-8 || abs(angle - halfPI * 3) < 1e-8) {
			return cv::Point2d(start.x, start.y + 100);
		}
		else {
			return cv::Point2d(start.x + 100, start.y + tan(angle) * 100);


		}
	}
};


struct InsLineSegment : public InsShape2D 
{
public:
	cv::Point2d start = cv::Point2d(0, 0);
	cv::Point2d end = cv::Point2d(0, 0);
public:
	InsLineSegment() {
		start = cv::Point2d(0, 0);
		end = cv::Point2d(0, 0);
	}
	InsLineSegment(cv::Point2d start_, cv::Point2d end_) {
		start = start_;
		end = end_;
	}
	InsLineSegment(double start_x, double start_y, double  end_x, double  end_y) {
		start = cv::Point2d(start_x, start_y);
		end = cv::Point2d(end_x, end_y);
	}
	InsLineSegment(cv::Point2d start_, double angle_) {
		start = start_;
		if (abs(angle_ - PI / 2) < 0.000000001 || abs(angle_ - PI * 3 / 2) < 0.00000001) {
			end = cv::Point2d(start_.x, start_.y + 100);
		}
		else {
			end = cv::Point2d(start_.x + 100, start_.y + tan(angle_) * 100);
		}
	}
};



struct InsRectangleAffine : public InsShape2D {
public:
	cv::Point2d center = cv::Point2d(0, 0);
	double width = 0;
	double height = 0;
	double angle = 0;
	double angleslant = 0;
	cv::Size2d size = cv::Size2d(width, height);
public:
	InsRectangleAffine() {
		center = cv::Point2d(0, 0);
		width = 0;
		height = 0;
		angle = 0;
		angleslant = 0;
		size = cv::Size2d(width, height);
	}
	InsRectangleAffine(cv::Point2d _center, double _width, double _height,
		double _angle, double _angleslant) {
		center = _center;
		width = _width;
		height = _height;
		angle = normalizeAngle(_angle);
		angleslant = normalizeAngle(_angleslant);
		size = cv::Size2d(width, height);
	}
	InsRectangleAffine(double _centerx, double _centery, double _width, double _height,
		double _angle, double _angleslant) {
		center = cv::Point2d(_centerx, _centery);
		width = _width;
		height = _height;
		angle = normalizeAngle(_angle);
		angleslant = normalizeAngle(_angleslant);
		size = cv::Size2d(width, height);
	}

	InsRectangleAffine(cv::Point2d _center, double _width, double _height, double _angle) {
		center = _center;
		width = _width;
		height = _height;
		angle = normalizeAngle(_angle);
		angleslant = 0;
		size = cv::Size2d(width, height);
	}

	InsRectangleAffine(cv::Point2d _center, cv::Size2f size, double _angle) {
		center = _center;
		width = size.width;
		height = size.height;
		angle = normalizeAngle(_angle);
		angleslant = 0;
		size = cv::Size2d(width, height);
	}

	InsRectangleAffine(double _centerx, double _centery, double _width, double _height, double _angle) {
		center = cv::Point2d(_centerx, _centery);
		width = _width;
		height = _height;
		angle = normalizeAngle(_angle);
		angleslant = 0;
		size = cv::Size2d(width, height);
	}
};



struct InsEllipse : public InsShape2D {
public:
	cv::Point2d Center;
	double RadiusL = 0;
	double RadiusS = 0;
	double angle = 0;
	InsRectangleAffine rectangle = InsRectangleAffine(cv::Point2d(0, 0), cv::Size2f(0, 0), angle);
public:
	InsEllipse(double _x, double _y, double _Radius1, double _Radius2, double _phi) {
		Center = cv::Point2d(_x, _y);
		RadiusL = _Radius1;
		RadiusS = _Radius2;
		angle = normalizeAngle(_phi);
		rectangle = InsRectangleAffine(cv::Point2d(_x, _y), cv::Size2f(_Radius1 * 2, _Radius2 * 2), normalizeAngle(_phi));
	}
	//
	InsEllipse() {
		Center = cv::Point2d(0, 0);
		RadiusL = 0;
		RadiusS = 0;
		angle = 0;
		rectangle = InsRectangleAffine(cv::Point2d(0, 0), cv::Size2f(0, 0), angle);
	}
	//
	InsEllipse(cv::Point2d c, double _Radius1, double _Radius2, double _phi) {
		Center = cv::Point2d(c.x, c.y);
		RadiusL = _Radius1;
		RadiusS = _Radius2;
		angle = normalizeAngle(_phi);
		rectangle = InsRectangleAffine(cv::Point2d(Center.x, Center.y), cv::Size2f(_Radius1 * 2, _Radius2 * 2), normalizeAngle(_phi));
	}
	//
	InsEllipse(InsRectangleAffine r_rect) {
		Center = cv::Point2d(r_rect.center.x, r_rect.center.y);
		RadiusL = r_rect.width / 2;
		RadiusS = r_rect.height / 2;
		angle = r_rect.angle;
		rectangle = r_rect;
	}
};






struct InsCircle : public InsShape2D {
public:
	cv::Point2d center = cv::Point2d(0, 0);
	double radius = 0;
public:
	InsCircle() {
		center = cv::Point2d(0, 0);
		radius = 0;
	}
	InsCircle(cv::Point2d center_, double radius_) {
		center = center_;
		radius = radius_;
	}
	InsCircle(double x, double y, double radius_) {
		center = cv::Point2d(x, y);
		radius = radius_;
	}
};



struct InsRectangle : public InsShape2D {
public:
	double x;
	double y;
	double width;
	double height;
public:
	InsRectangle() {
		x = 0;
		y = 0;
		width = 0;
		height = 0;
	}
	InsRectangle(double _x, double _y, double _width, double _height) {
		x = _x;
		y = _y;
		width = _width;
		height = _height;
	}
	InsRectangle(cv::Rect rect) {
		x = rect.x;
		y = rect.y;
		width = rect.width;
		height = rect.height;
	}
	cv::Rect Trans() {
		return cv::Rect(x,y,width,height);
	}

};




struct InsPolygon : public InsShape2D {
public:
	vector<cv::Point2f> points;
public:
	InsPolygon() {
		points = {};
	}
	InsPolygon(vector<cv::Point2f> _points) {
		points = _points;
	}
};




struct InsCircularAnnulusSection : public InsShape2D {
public:
	double x;
	double y;
	double radius;
	double radiusspan;
	double angleStart;
	double angleSpan;
public:
	InsCircularAnnulusSection() {
		x = 0;
		y = 0;
		radius = 0;
		radiusspan = 0;
		angleStart = 0;
		angleSpan = 0;
	}
	InsCircularAnnulusSection(double x_,double y_, double radius_, double radiusspan_, double angleStart_, double angleSpan_) {
		x = x_;
		y = y_;
		radius = radius_;
		radiusspan = radiusspan_;
		angleStart = angleStart_;
		angleSpan = angleSpan_;
	}
};




struct InsEllipticalAnnulusSection : public InsShape2D {
public:
	double x;
	double y;
	double radiusl;
	double radiuss;
	double radiusspan;
	double angle;
	double angleStart;
	double angleSpan;
public:
	InsEllipticalAnnulusSection() {
		x = 0;
		y = 0;
		radiusl = 0;
		radiuss = 0;
		radiusspan = 0;
		angle = 0;
		angleStart = 0;
		angleSpan = 0;
	}
	InsEllipticalAnnulusSection(double x_, double y_, double radiusl_, double radiuss_, double radiusspan_, double angle_, double angleStart_, double angleSpan_) {
		x = x_;
		y = y_;
		radiusl = radiusl_;
		radiuss = radiuss_;
		radiusspan = radiusspan_;
		angle = normalizeAngle(angle_);
		angleStart = normalizeAngle(angleStart_);
		angleSpan = angleSpan_;
	}
};






//////////////////////////////c++内部3d图形



struct InsLine3D {
public:
	cv::Point3d start = cv::Point3d(0, 0, 0);   // 起点
	cv::Point3d direction = cv::Point3d(0, 0, 1);  // 方向向量

public:
	InsLine3D() {
		start = cv::Point3d(0, 0, 0);
		direction = cv::Point3d(0, 0, 1);  // 默认沿 z 轴
	}

	// 使用起点和终点来定义直线
	InsLine3D(cv::Point3d start_, cv::Point3d end_, int i) {
		start = start_;
		direction = cv::Point3d(end_.x - start_.x, end_.y - start_.y, end_.z - start_.z);
		normalizeDirection();
	}

	// 使用起点和方向向量来定义直线
	InsLine3D(cv::Point3d start_, cv::Point3d direction_) {
		start = start_;
		direction = direction_;
		normalizeDirection();
	}

	// 使用起点和方向角度（欧拉角）来定义直线
	InsLine3D(cv::Point3d start_, double pitch, double yaw) {
		start = start_;
		// 根据 pitch 和 yaw 角度计算方向向量
		direction.x = cos(pitch) * cos(yaw);
		direction.y = cos(pitch) * sin(yaw);
		direction.z = sin(pitch);
		normalizeDirection();
	}


private:
	// 归一化方向向量
	void normalizeDirection() {
		double magnitude = sqrt(direction.x * direction.x + direction.y * direction.y + direction.z * direction.z);
		if (magnitude > 1e-8) {
			direction.x /= magnitude;
			direction.y /= magnitude;
			direction.z /= magnitude;
		}
	}
};



struct InsLineSegment3D {
public:
	cv::Point3d start = cv::Point3d(0, 0, 0);   // 起点
	cv::Point3d end = cv::Point3d(0, 0, 1);      // 终点

public:
	InsLineSegment3D() {
		start = cv::Point3d(0, 0, 0);
		end = cv::Point3d(0, 0, 1);  // 默认沿 z 轴
	}

	// 使用起点和终点来定义直线
	InsLineSegment3D(cv::Point3d start_, cv::Point3d end_) {
		start = start_;
		end = end_;
	}

	// 获取线段长度
	double length() const {
		return cv::norm(end - start);
	}

	// 获取方向向量（归一化）
	cv::Point3d direction() const {
		cv::Point3d dir = end - start;
		double len = cv::norm(dir);
		return len > 1e-8 ? dir / len : cv::Point3d(0, 0, 0); // 避免除以零
	}

	// 获取线段中点
	cv::Point3d midpoint() const {
		return (start + end) * 0.5;
	}

	// 判断点是否在线段上
	bool isPointOnSegment(const cv::Point3d& point, double tolerance = 1e-6) const {
		double dist1 = cv::norm(point - start);
		double dist2 = cv::norm(point - end);
		return std::abs(dist1 + dist2 - length()) < tolerance;
	}

	//// 计算点到线段的最短距离
	//double distanceToPoint(const cv::Point3d& point) const {
	//	cv::Point3d dir = direction();
	//	cv::Point3d v = point - start;
	//	double t = v.dot(dir);  // 点在方向向量上的投影

	//	// 限制 t 在 [0, length] 范围内
	//	t = std::max(0.00d, std::min((double)length(), t));

	//	// 计算最近点并返回距离
	//	cv::Point3d closestPoint = start + t * dir;
	//	return cv::norm(point - closestPoint);
	//}
};





struct InsCircle3D {
public:
	cv::Point3d center; // 圆心
	cv::Point3d circledirection;   // 圆的方向向量
	double radius;          // 圆的半径

	// 
	InsCircle3D() {
		center = cv::Point3d(0, 0, 0);
		circledirection = cv::Point3d(0, 0, 1);
		radius = 1;
	}

	//
	InsCircle3D(const cv::Point3d& center_, const cv::Point3d& circledirection_, double radius_) {
		center = center_;
		circledirection = circledirection_;
		radius = radius_;
	}
};








struct InsPlane3D {
	cv::Point3d normal;  // 法向量 (A, B, C)
	double D;            // 常数项 D

	//
	InsPlane3D() {
		normal = cv::Point3d(0, 0, 0);
		D = 1;
	}
	// 构造函数，直接传入法向量和D
	InsPlane3D(cv::Point3d normal_, double D_) : normal(normal_), D(D_) {}

	// 构造函数，通过法向量和点计算D
	InsPlane3D(cv::Point3d normal_, cv::Point3d point) : normal(normal_) {
		D = -(normal_.x * point.x + normal_.y * point.y + normal_.z * point.z);
	}

	// 通过点的坐标来判断它是否在平面上
	bool isPointOnPlane(const cv::Point3d& point) const {
		return std::abs(normal.x * point.x + normal.y * point.y + normal.z * point.z + D) < 1e-6;
	}

	// 计算平面上给定点的Z值 (假设平面不平行于Z轴)
	bool getZ(double x, double y, double& Z) const {
		// 如果 C == 0，则平行于 Z 轴
		if (std::abs(normal.z) < 1e-6) {
			Z = 0;
			return false;
		}
		Z = -(normal.x * x + normal.y * y + D) / normal.z;
		return true;
	}
};



struct InsCylinder3D {
public:
	cv::Point3d axispoint; // 圆柱轴线上任意一点
	cv::Point3d axisdirection;   // 圆柱轴线的方向向量
	double radius;          // 圆柱的半径
	double height;          // 圆柱的高度

	// 
	InsCylinder3D() {
		axispoint = cv::Point3d(0, 0, 0);
		axisdirection = cv::Point3d(0, 0, 1);
		radius = 1;
		height = 1;
	}

	//
	InsCylinder3D(const cv::Point3d& axis_point_, const cv::Point3d& axis_dir_, double radius_, double height_) {
		axispoint = axis_point_;
		axisdirection = axis_dir_;
		radius = radius_;
		height = height_;
	}

	// 计算圆柱面上某个角度对应的点
	cv::Point3d getPointOnSurface(double angle, double height_offset) const {
		// 通过角度计算圆柱面上的点，height_offset为沿着圆柱轴线的偏移
		cv::Point3d radial_vec = radius * cv::Point3d(cos(angle), sin(angle), 0);
		cv::Point3d point_on_surface = axispoint + radial_vec + axisdirection * height_offset;
		return point_on_surface;
	}

	// 计算点是否在圆柱表面
	bool isPointOnSurface(const cv::Point3d& point, double tolerance = 1e-5) const {
		cv::Point3d vec = point - axispoint;
		// 点到圆柱轴的距离
		double dist_to_axis = cv::norm(vec.cross(axisdirection)) / cv::norm(axisdirection);
		// 判断点是否在圆柱的表面
		return (std::abs(dist_to_axis - radius) < tolerance);
	}



	// 计算球体的体积
	double CountVolume() {
		return PI * std::pow(radius, 2) * height;
	}

	//计算表面积
	double CountSurfaceArea() {
		return 2 * PI * radius * (radius + height);
	}
};



struct InsSphere3D {
public:
	cv::Point3d center; // 球心
	double radius;      // 半径

	// 默认构造函数
	InsSphere3D() {
		center = cv::Point3d(0, 0, 0);
		radius = 1.0;
	}

	// 构造函数，带参数
	InsSphere3D(const cv::Point3d& center_, double radius_) {
		center = center_;
		radius = radius_;
	}

	// 计算球面上某个点的三维坐标( theta 为极角，phi 为方位角)
	cv::Point3d getPointOnSurface(double theta, double phi) const {
		// 使用球坐标系公式计算球面上的点
		double x = center.x + radius * sin(theta) * cos(phi);
		double y = center.y + radius * sin(theta) * sin(phi);
		double z = center.z + radius * cos(theta);
		return cv::Point3d(x, y, z);
	}

	// 计算点是否在球体表面
	bool isPointOnSurface(const cv::Point3d& point, double tolerance = 1e-5) const {
		// 计算点到球心的距离
		double distance = cv::norm(point - center);
		// 判断点是否在球面上
		return (std::abs(distance - radius) < tolerance);
	}

	// 计算点是否在球体内部
	bool isPointInside(const cv::Point3d& point) const {
		// 计算点到球心的距离
		double distance = cv::norm(point - center);
		// 判断点是否在球体内部
		return distance <= radius;
	}


	// 计算球体的体积
	double CountVolume() {
		return (4.0 / 3.0) * PI * std::pow(radius, 3);
	}

	//计算表面积
	double CountSurfaceArea() {
		return 4 * PI * std::pow(radius, 2);
	}
};



struct InsBox3D {
public:
	cv::Point3d center;      // 盒子的中心点
	cv::Point3d size;        // 尺寸：长、宽、高
	cv::Vec3d orientation;   // 方向（用欧拉角：绕x, y, z轴的旋转角度）

	// 
	InsBox3D() {
		center = cv::Point3d(0, 0, 0);
		size = cv::Point3d(1, 1, 1);
		orientation = cv::Vec3d(0, 0, 0);
	}

	// 
	InsBox3D(const cv::Point3d& center_, const cv::Point3d& size_, const cv::Vec3d& orientation_) {
		center = center_;
		size = size_;
		orientation = orientation_;
	}

	// 获取Box的8个顶点（考虑方向旋转）
	std::vector<cv::Point3d> getVertices() const {
		std::vector<cv::Point3d> vertices;
		// 半尺寸
		cv::Point3d halfSize = size * 0.5;
		// 8个顶点的相对位置（以中心为原点）
		std::vector<cv::Point3d> offsets = {
			{-halfSize.x, -halfSize.y, -halfSize.z},
			{ halfSize.x, -halfSize.y, -halfSize.z},
			{ halfSize.x,  halfSize.y, -halfSize.z},
			{-halfSize.x,  halfSize.y, -halfSize.z},
			{-halfSize.x, -halfSize.y,  halfSize.z},
			{ halfSize.x, -halfSize.y,  halfSize.z},
			{ halfSize.x,  halfSize.y,  halfSize.z},
			{-halfSize.x,  halfSize.y,  halfSize.z}
		};
		// 考虑旋转（使用欧拉角进行旋转，假设绕X、Y、Z轴的旋转）
		cv::Matx33d rotationMatrix = getRotationMatrix(orientation);
		// 计算每个顶点的真实位置
		for (const auto& offset : offsets) {
			cv::Point3d rotated_offset = cv::Point3d(rotationMatrix * cv::Vec3d(offset));
			vertices.push_back(center + rotated_offset);
		}
		return vertices;
	}
private:
	// 根据欧拉角计算旋转矩阵
	cv::Matx33d getRotationMatrix(const cv::Vec3d& angles) const {
		// 分别计算绕x, y, z轴的旋转矩阵
		cv::Matx33d Rx = {
			1,           0,            0,
			0, cos(angles[0]), -sin(angles[0]),
			0, sin(angles[0]),  cos(angles[0])
		};
		cv::Matx33d Ry = {
			cos(angles[1]), 0, sin(angles[1]),
			0, 1, 0,
			-sin(angles[1]), 0, cos(angles[1])
		};
		cv::Matx33d Rz = {
			cos(angles[2]), -sin(angles[2]), 0,
			sin(angles[2]),  cos(angles[2]), 0,
			0, 0, 1
		};
		// 组合旋转矩阵
		return Rz * Ry * Rx; // 先x轴，再y轴，最后z轴
	}
};







//////////////////////////////////提供给c#
struct ccInsImage {
	unsigned char * data;
	int width;
	int height;
	int stride;
	int channels;
};


struct ccInsPoint
{
	double X;
	double Y;
};


struct ccInsLine
{
	double X;
	double Y;
	double Rotation;
};

struct ccInsLineSegment
{
	double StartX;
	double StartY;
	double EndX;
	double EndY;
};

struct ccInsCircle
{
	double CenterX;
	double CenterY;
	double Radius;
};

struct ccInsEllipse
{
	double CenterX;
	double CenterY;
	double RadiusX;
	double RadiusY;
	double Rotation;
};

struct ccInsRotatedRect
{
	double CenterX;
	double CenterY;
	double SideXLength;
	double SideYLength;
	double Rotation;
};

struct ccInsRectangle
{
	double X;
	double Y;
	double Width;
	double Height;
};

struct ccInsAffinedRect
{
	double CenterX;
	double CenterY;
	double SideXLength;
	double SideYLength;
	double Rotation;
	double Skew;
};

struct ccInsPolygon
{
	double* Xs;
	double* Ys;
	int NumPoints;
};


struct ccInsSearchRegion
{
	double CenterX;
	double CenterY;
	double Angle;
	double Width_SearchLength;
	double Height_Projection;
};


struct ccInsCalipers
{
	double* CenterXs;
	double* CenterYs;
	double* Degrees;
	double* Width_SearchLengths;
	double* Height_Projections;
	int SearchRegionsNum;
};


struct ccInsCircularAnnulusSection {
	double CenterX;
	double CenterY;
	double Radius;
	double RadiusSpan;
	double AngleStart;
	double AngleSpan;
};


struct ccInsEllipticalAnnulusSection {
	double CenterX;
	double CenterY;
	double RadiusX;
	double RadiusY;
	double RadiusSpan;
	double Rotation;
	double AngleStart;
	double AngleSpan;
};



struct ccInsPoint3D
{
	double X;
	double Y;
	double Z;
};


struct ccInsLine3D {
	double StartX;
	double StartY;
	double StartZ;
	double DirectionX;
	double DirectionY;
	double DirectionZ;
};


struct ccInsPlane3D {
	double NormalX;
	double NormalY;
	double NormalZ;
	double D;
};

struct ccInsLineSegment3D {
	double StartX;
	double StartY;
	double StartZ;
	double EndX;
	double EndY;
	double EndZ;
};




struct ccInsCylinder3D {
	double AxisPointX;
	double AxisPointY;
	double AxisPointZ;
	double  AxisDirectionX;
	double  AxisDirectionY;
	double  AxisDirectionZ;
	double Radius;
	double Height;
};



struct ccInsSphere3D {
	double CenterX;
	double CenterY;
	double CenterZ;
	double Radius;
};



struct ccInsBox3D {
	double CenterX;
	double CenterY;
	double CenterZ;
	double SizeX;
	double SizeY;
	double SizeZ;
	double OrientationX;
	double OrientationY;
	double OrientationZ;
};