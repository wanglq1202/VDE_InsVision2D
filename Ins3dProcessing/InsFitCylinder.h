//#pragma once
//#include"pch.h"
//#include <iostream>
//#include <vector>
//#include <list>
//
//#include "InsDefineBase.h"
//#include "FunctionBase.h"
//#include "InsVision2DBase.h"
//
//#include <pcl/point_types.h>
//#include <pcl/sample_consensus/method_types.h>
//#include <pcl/sample_consensus/model_types.h>
//#include <pcl/segmentation/sac_segmentation.h>
//#include <pcl/filters/voxel_grid.h>
//#include <pcl/features/normal_3d.h>
//
//
//using namespace std;
//
//
//
//struct ParamNamesFittingCylinder {
//	double DistanceThreshold = 0.01;
//	int Maxiterations = 3000;
//	int MaxPointNum = 3000;
//	int FittingType = 0;          //0:ransac   1.×îÐ¡¶þ³Ë
//};
//
//
//
//
//class FittingCylinder : public InsVision2DBase
//{
//public:
//	FittingCylinder();
//	bool SetParameters(vector<cv::Point3d>& points, ParamNamesFittingCylinder param);
//	bool run();
//	bool fiterror();
//public:
//	bool fitCylinderpcl(pcl::PointCloud<pcl::PointXYZ>::Ptr points, InsCylinder3D& result, int pointsnumthre, int Maxiterations, double DistanceThreshold);
//	bool fitCylinderLeastSquare(const std::vector<cv::Point3d>& points, InsCylinder3D& result);
//private:
//	double m_dDistanceThreshold = 0.01;
//	int m_nMaxiterations = 3000;
//	int m_nMaxPointNum = 3000;
//	int m_nFittingType = 0;
//private:
//	vector<cv::Point3d> PointsInput;
//public:
//	int PointsInputNums;
//	
//	InsCylinder3D cylinderresult;
//	vector<double>   Distances;
//	
//	double RMS;
//private:
//	double time1, time2, time3;
//	InsMath insmathobject;
//};
//
//
//
//
//
//
//
//typedef struct CFitCylinderResult_Ins
//{
//	ccInsCylinder3D cylinderresult;
//	
//	double* Distances;
//	int* used;
//	
//	double RMS;
//
//};