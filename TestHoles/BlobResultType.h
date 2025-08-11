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
	//double* contourx;
	//double* contoury;
	int contourlength;

};



struct connectregion {
	int rowstart;
	int rownums;     //等于col_informations的长度
	int* col_informations;
	int* col_informations_forrow;   //每行的col_informations有几个元素

};



struct contoursofregion {
	contour contouroutside;  //外层轮廓
    //
	contour* contourinside; //孔轮廓
	int contoursinsidenum;
};




struct BlobConnectionResult
{
	int ID;
	int FilteredOut;               //是否为未被选中
	//
	connectregion connectregion;    //游程表示的连通域
	contoursofregion contours;
	//
	ccInsRectangle ImageBoundingBox;
	ccInsRotatedRect  BoundingBox;
	ccInsRotatedRect  PrincipalBoundingBox;
	ccInsRotatedRect  MinAreaBoundingBox;
	//
	double  Area;                                   //面积
	double  Perimeter;                              //周长
	double  NumHoles;                               //孔个数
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

};




//struct BlobConnectionResult
//{
//	int ID;
//	int FilteredOut;               //是否为未被选中
//	//
//	connectregion connectregion;    //游程表示的连通域
//	contoursofregion contours;
//	//
//	double Area;
//	double CenterOfMassX;
//	double CenterOfMassY;
//	double Perimeter;   //周长
//	double ACircularity;
//	double ACircularityRMS;
//	double Angle;
//	//
//	ccInsRectangle Rectangle1;
//	ccInsRotatedRect  Rectangle2;
//	//
//	double InertiaMax;
//	double InertiaMin;
//	double InertiaX;
//	double InertiaY;
//	double Elongation;             // InertiaMin/InertiaMax 
//};





struct BlobConnectionResults {
	BlobConnectionResult* blobresult_unfiltered;
	int blobresult_unfiltered_nums;
	//
	BlobConnectionResult* blobresult_filtered;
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