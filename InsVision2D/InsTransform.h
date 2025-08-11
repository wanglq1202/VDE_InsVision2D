#pragma once
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include"InsDefineBase.h"
#include"InsMath.h"
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
#define DEG2RAD(x) ((x)*PI/180.)  //角度转弧度
#define RAD2DEG(x) ((x)*180./PI)  //弧度转角度 
#define ACCURACY 1e-16

using namespace Eigen;
using namespace std;

//
//#ifdef INSVISION2D_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
//#define CoreDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
//#else
//#define CoreDLL_API __declspec(dllimport)  // 同上
//#endif





struct TransformMatrix {
	/*Matrix<double, 2, 2> _matrix;*/
	double _matrix00 = 0;
	double _matrix01 = 0;
	double _matrix10 = 0;
	double _matrix11 = 0;
	//
	double _translationX = 0;
	double _translationY = 0;
	double _rotation = 0;
	double _rotationX = 0;
	double _rotationY = 0;
	double _scaling = 1;
	double _scalingX = 1;
	double _scalingY = 1;
	double _skew = 0;
	double _aspect = 1;              //_scalingY/_scalingX
};



class  InsTransform2DLinear
{
public:
	double _translationX = 0;
	double _translationY = 0;
	double _rotation = 0;
	double _rotationX = 0;
	double _rotationY = 0;
	double _scaling = 1;
	double _scalingX = 1;
	double _scalingY = 1;
	double _skew = 0;
	double _aspect = 1; // _scalingY/_scalingX
public:
	Matrix<double, 2, 2> _matrix;
	void GetTransformMatrix(TransformMatrix& transformMatrix);
	Matrix<double, 2, 2>  GetAffineMatrix();
	bool IsDirect(Matrix<double, 2, 2> matrix);
	bool IsDirect();
	bool IsSimilarity(Matrix<double, 2, 2> matrix);
	bool IsSimilarity();  // 判断仿射转换是否保持形状，即只存在缩放
public:
	InsTransform2DLinear();
	InsTransform2DLinear(const InsTransform2DLinear& other);

public:
	//void SetTranslationX(double value);
	//void SetTranslationY(double value);
	void SetRotation(double value);
	void SetScaling(double value);
	void SetSkew(double value);
	void SetAspect(double value);

public:
	void GetMatrixElementsTranslation(double& elem00, double& elem01, double& elem10, double& elem11, double& translationX, double& translationY);
	double GetMatrixElement(int row, int col);
	vector<double> GetMatrix();
	void SetSCalingAspectRotationSkewTranslation(double scaling, double aspect, double rotation, double skew, double translationX, double translationY);
	void SetScalingsRotationsTranslation(double scalingX, double scalingY, double rotationX, double rotationY, double translationX, double translationY);
	void SetMatrixElement(int row, int column, double value);
	void matrixToSingleValues();
	void SetMatrixElementsTranslation(double elem00, double elem01, double elem10, double elem11, double translationX, double translationY);
	void GetCoordinationXY(double rad, double& x, double& y);
	InsTransform2DLinear Compose(InsTransform2DLinear rightSide);
	InsTransform2DLinear Invert();
	//
	void SetMatrixElementsTranslation(InsTransform2DLinear& trans, double elem00, double elem01, double elem10, double elem11, double translationX, double translationY);
	InsTransform2DLinear CreateInsTransform2DLinearByMatrix(Matrix<double, 3, 3> matrix3);

private:
	void MapPoint(double x, double y, double& mappedX, double& mappedY);
	void MapPoints(vector<cv::Point2d> points, vector<cv::Point2d>& mappedPoints);
	void MapVector(double x, double y, double& mappedX, double& mappedY);
	double  MapAngle(double rad);
	double MapAngle_Degree(double degree);
	double MapArea(double area);

private:
	Matrix<double, 2, 2> CreateMatrix2();
private:
	InsMath insmathobject;
};


