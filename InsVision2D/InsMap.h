#pragma once
#include "pch.h"
#include <iostream>
#include <opencv2/core.hpp>
#include <opencv2/highgui.hpp>
#include <opencv2/imgproc.hpp>
#include"InsTransform.h"
#include"InsMath.h"
#include <Eigen/Dense>
#include <Eigen/Geometry>
#include <Eigen/Core>
#define DEG2RAD(x) ((x)*PI/180.)  //角度转弧度
#define RAD2DEG(x) ((x)*180./PI)  //弧度转角度 
#define ACCURACY 1e-16

using namespace Eigen;
using namespace std;




// 【圆锥曲线工具类】
// 用于做
class InsConics
{
public:
	double M_PI = PI;
	double M_2PI = PI * 2;
	double M_PI_2 = PI / 2;
	double M_3PI_2 =PI*3 / 2;
	double M_PI_4 = PI / 4;

public:
	vector<double> TransformCentered(vector<double> coefs, InsTransform2DLinear trans);
	double FormatAngle(double angle);
	double FormatAngle2(double angle);
	double FormatAngle3(double angle);
};



#ifdef INSVISION2D_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define CoreDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define CoreDLL_API __declspec(dllimport)  // 同上
#endif



class CoreDLL_API  MapTools {
public:
	void MapAngle(double inputRad, double& outputRad);
	double MapAngle(double inputRad);
	void MapAngles(vector<double> inputRads, vector<double>& outputRads);
	void MapAngle_Degree(double inputDegree, double& outputDegree);
	void MapAngles_Degree(vector<double> inputDegrees, vector<double>& OutputDegrees);
	//
	void MapPoint(double inputPointx, double inputPointy, double& outputPointx, double& outputPointy);
	void MapPoints(vector<double> inputPointsx, vector<double> inputPointsy,
		vector<double>& outputPointsx, vector<double>& outputPointsy);
	void MapPoints(ccInsPoint* inputPoints, ccInsPoint*& outputPoints, int length);
	void MapPoints(vector<ccInsPoint> inputPoints, vector<ccInsPoint>& outputPoints);
	//
	void MapRectangle(InsRectangle inputrectangle, InsRectangleAffine& outRectangleAffine);
	void MapRectangles(vector<InsRectangle> inputrectangles, vector<InsRectangleAffine>& outputRectangleAffines);
	//
	void MapRectangleAffine(InsRectangleAffine inputrectangleAffine, InsRectangleAffine& outputRectangleAffine);
	void MapRectangleAffines(vector<InsRectangleAffine> inputrectangleAffines, vector<InsRectangleAffine>& outputRectangleAffines);
	//
	void MapPolygon(vector<double> inputpolygonx, vector<double> inputpolygony, vector<double>& outputPolygonx, vector<double>& outputPolygony);
	void MapPolygons(vector<vector<double>> inputpolygonsx, vector<vector<double>> inputpolygonsy,
		vector<vector<double>>& outputPolygonsx, vector<vector<double>>& outputPolygonsy);
	//
	void MapCircle(InsCircle inputcircle, InsEllipse& outputEllipse);
	void MapCircles(vector<InsCircle> inputcircles, vector<InsEllipse>& outputEllipses);
	//
	void MapEllipse(InsEllipse inputEllipse, InsEllipse& outputEllipse);
	void MapEllipses(vector<InsEllipse> inputEllipses, vector<InsEllipse>& outputEllipses);
	//
	void MapCircularAnnulusSection(InsCircularAnnulusSection inputcircleAnnulusSection, InsEllipticalAnnulusSection& outputEllipseAnnulusSection);
	void MapCircularAnnulusSections(vector<InsCircularAnnulusSection> inputcircleAnnulusSections, vector<InsEllipticalAnnulusSection>& outputEllipseAnnulusSections);
	//
	void MapEllipticalAnnulusSection(InsEllipticalAnnulusSection inputEllipseAnnulusSection, InsEllipticalAnnulusSection& outputEllipseAnnulusSection);
	void MapEllipticalAnnulusSections(vector<InsEllipticalAnnulusSection> inputEllipseAnnulusSections, vector<InsEllipticalAnnulusSection>& outputEllipseAnnulusSections);




	InsEllipse  ReduceCenteredEllipse(vector<double> coefs);
	InsEllipse  TransformCenteredEllipse(InsEllipse ellipseinput, InsTransform2DLinear trans);
	//
	void MapVector(double x, double y, double& mappedX, double& mappedY);
	double MapArea(double area);


public:
	void SetTransformSCalingAspectRotationSkewTranslation(TransformMatrix transform);
	void SetTransformScalingsRotationsTranslation(TransformMatrix transform);
	void SetTransformMatrixElementsTranslation(TransformMatrix transform);
	void SetMatrixElement(TransformMatrix transform, int row, int column, double value);
	//
private:
	InsTransform2DLinear Transform2DLinearobj;
	InsConics InsConicsobj;
	InsMath insmathobject;
public:
	Matrix<double, 2, 2> matrixtransform;
	//
	double matrixtransform00;
	double matrixtransform01;
	double matrixtransform10;
	double matrixtransform11;
	//
	double translationX = 0;
	double translationY = 0;
	double rotation = 0;
	double rotationX = 0;
	double rotationY = 0;
	double scaling = 1;
	double scalingX = 1;
	double scalingY = 1;
	double skew = 0;
	double aspect = 1;
public:
	double processingtime = 0;
	void mapAngle(double cx, double cy, double radius, double theta, double* result);
};



