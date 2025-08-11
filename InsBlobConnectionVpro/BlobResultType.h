#pragma once
#include <cmath>
#include<opencv2/opencv.hpp>
#include <ctime>
#include <opencv2\highgui\highgui.hpp>  
#include <algorithm>
#include <stdlib.h>
#include <numeric>
#include <vector>
#include <iostream>
#include "InsDefineBase.h"
//
using namespace std;


enum BoundingboxStyle_Blob {
	MinArea,
	Principal
};



struct contour {
	ccInsPoint* contour;
	int contourlength;

};






struct BlobConnectionResultVPro
{
	int ID;
	int FilteredOut;               //是否为未被选中
	//
	contour contourpoints;
	//
	ccInsRectangle ImageBoundingBox;
	ccInsRotatedRect  BoundingBox;
	ccInsRotatedRect  PrincipalBoundingBox;
	ccInsRotatedRect  MinAreaBoundingBox;
	//
	double  Area;                                   //面积
	double  Perimeter;                              //周长
	double  NumChildrens;                         //子轮廓个数
	double  CenterMassX;                            //质心X
	double  CenterMassY;                           //质心Y
	double  InertiaX;
	double  InertiaY;
	double  InertiaMin;
	double  InertiaMax;
	double  Elongation;                             //InertiaMax/InertiaMin
	double  Angle;                                  //RotatedRect角度
	double  ACircularity;                         //圆度
	double  ACircularityRMS;                        //rms圆度
	double  ImageBoundCenterX;                       //rect.x + 0.5*rect.width
	double  ImageBoundCenterY;                       //rect.y + 0.5*rect.height
	double  ImageBoundMinX;                        //rect.x
	double  ImageBoundMaxX;                         //rect.x+ rect.width
	double  ImageBoundMinY;                         //rect.y
	double  ImageBoundMaxY;                         //rect.y+ rect.height
	double  ImageBoundWidth;                         //rect.width
	double  ImageBoundHeight;                        //rect.height
	double  ImageBoundAspect;                       //rect.height / rect.width
	double  BoundCenterX;
	double  BoundCenterY;
	double  BoundWidth;
	double  BoundHeight;
	double  BoundAspect;
	//新增
	double  MinAreaBoundCenterX;
	double  MinAreaBoundCenterY;
	double  MinAreaBoundWidth;
	double  MinAreaBoundHeight;
	double  MinAreaBoundAspect;
	double  PrincipalBoundCenterX;
	double  PrincipalBoundCenterY;
	double  PrincipalBoundWidth;
	double  PrincipalBoundHeight;
	double  PrincipalBoundAspect;
	//[0403]
	int ConnectivityLabel;
	int Fatherindex;
	int* ChildrenIDFiltered;
	int NumChildrenFiltered;
	int* ChildrenIDUnFiltered;
	int NumChildrenUnFiltered;

};





struct BlobConnectionResults {
	BlobConnectionResultVPro* blobresult_unfiltered;
	int blobresult_unfiltered_nums;
	//
	BlobConnectionResultVPro* blobresult_filtered;
	int blobresult_filtered_nums;
};



















//
//
//
//struct region{
//	connectregion connectregion;    //游程表示的连通域
//	//
//	contoursofregion contours;
//
//	//void clear() {
//	//	//
//	//	connectregion.clear();
//	//	//
//	//	contouroutside.clear();
//	//	//
//	//	for (int i = 0; i < contoursinsidenum;i++) {
//	//		contourinside[i].clear();
//	//	}
//	//	delete[] contourinside;
//	//	contourinside = nullptr;
//	//}
//
//};
//
//
//
//struct regions{
//	region* connectedregions;
//	int regionsnum;
//	//
//
//	//void clear() {
//	//	for (int i = 0; i < regionsnum; i++) {
//	//		connectedregions[i].clear();
//	//	}
//	//	delete[] connectedregions;
//	//	connectedregions = nullptr;
//	//}
//};