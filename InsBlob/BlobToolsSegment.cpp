#include "pch.h"
#include"BlobTools.h"
#include <core/types_c.h>
#include <core/core_c.h>
#include <imgproc/imgproc_c.h>
//#include "precomp.hpp"
#include "opencv2/core/hal/intrin.hpp"
#include"findcontours.h"



void  InsBlob::myFindContours(const Mat& src, vector<vector<Point>>& contours, vector<int>& hierarchy,
	int retr = RETR_LIST, int method = CHAIN_APPROX_SIMPLE, Point offset = Point(0, 0))
{
	CvMat c_image = cvMat(src);
	//Mat c_image = src;

	MemStorage storage(cvCreateMemStorage());
	CvSeq* _ccontours = 0;

	//cvFindContours(&c_image, storage, &_ccontours, sizeof(CvContour), retr, method, CvPoint(offset));
	cvFindContours(&c_image, storage, &_ccontours, sizeof(CvContour), retr, method, cvPoint(offset.x, offset.y));

	if (!_ccontours)
	{
		contours.clear();
		return;
	}
	Seq<CvSeq*> all_contours(cvTreeToNodeSeq(_ccontours, sizeof(CvSeq), storage));
	int total = (int)all_contours.size();
	contours.resize(total);

	SeqIterator<CvSeq*> it = all_contours.begin();
	for (int i = 0; i < total; i++, ++it)
	{
		CvSeq* c = *it;
		((CvContour*)c)->color = (int)i;
		int count = (int)c->total;
		int* data = new int[count * 2];
		cvCvtSeqToArray(c, data);
		for (int j = 0; j < count; j++)
		{
			contours[i].push_back(Point(data[j * 2], data[j * 2 + 1]));
		}
		delete[] data;
	}

	hierarchy.resize(total);
	it = all_contours.begin();
	for (int i = 0; i < total; i++, ++it)
	{
		CvSeq* c = *it;
		//int h_next = c->h_next ? ((CvContour*)c->h_next)->color : -1;
		//int h_prev = c->h_prev ? ((CvContour*)c->h_prev)->color : -1;
		//int v_next = c->v_next ? ((CvContour*)c->v_next)->color : -1;
		int v_prev = c->v_prev ? ((CvContour*)c->v_prev)->color : -1;
		//hierarchy[i] = Vec2i( v_next, v_prev);

		hierarchy[i] = v_prev;
	}
	storage.release();
}




//【获取轮廓1】获取轮廓信息
bool InsBlob::GetContours(Mat& ImageThreshcut) {
	//【1】异常退出
	this->ContoursOri.clear();
	this->HierarchyOri.clear();
	//
	this->Contours.clear();
	//this->Hierarchy.clear();
	this->Hierarchy_1.clear();
	this->ContoursDisplay.clear();

	if (ImageThreshcut.data == nullptr) {
		return false;
	}


	//【2】提取轮廓
	double start = static_cast<double>(getTickCount());
	double time1, time2, time3, time4, time5;


	vector<double> contlengthstemp;
	vector<vector<int>> SonIndexsOri;


	vector<int> type;
	if (this->MaxResultsNum < 1) {
		getcontourstool.GetContoursByRuns(ImageThreshcut, ContoursOri, contlengthstemp, type, this->HierarchyOri, SonIndexsOri, this->maskrect.x, this->maskrect.y,MAXINT);   //,SonIndexsOri
	}
	else {
		getcontourstool.GetContoursByRuns(ImageThreshcut, ContoursOri, contlengthstemp, type, this->HierarchyOri, SonIndexsOri, this->maskrect.x, this->maskrect.y, this->MaxResultsNum);   //,SonIndexsOri

	}



	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	start = static_cast<double>(getTickCount());
	//
	//map<int, int> indexmap;
	ConnectivityLabels.clear();
	vector<vector<int>> SonIndexsOri__;
	vector<int> indexmap;
	//
	for (int i = 0; i < this->ContoursOri.size(); i++) {
		indexmap.push_back(-1);
		if (contlengthstemp[i] >= this->AreaMin) {
			indexmap[i] = this->Hierarchy_1.size();
			this->Contours.push_back(ContoursOri[i]);
			this->ConnectivityLabels.push_back(type[i]);     //连通域特性这里已经得到了
			this->Hierarchy_1.push_back(HierarchyOri[i]);      //父轮廓索引HierarchyOri[i][1]
			//
			SonIndexsOri__.push_back(SonIndexsOri[i]);
		}
	}


	BlobsRelation.clear();
	HolesRelation.clear();
	vector<int> temp;
	for (int i = 0; i < SonIndexsOri__.size(); i++) {
		if (this->ConnectivityLabels[i] == 1) {
			//blob
			temp.clear();
			for (int j = 0; j < SonIndexsOri__[i].size(); j++) {
				if (indexmap[SonIndexsOri__[i][j]] != -1) {
					temp.push_back(indexmap[SonIndexsOri__[i][j]]);
				}
			}
			BlobsRelation[i] = temp;
		}
		else {
			//hole
			temp.clear();
			for (int j = 0; j < SonIndexsOri__[i].size(); j++) {
				if (indexmap[SonIndexsOri__[i][j]] != -1) {
					temp.push_back(indexmap[SonIndexsOri__[i][j]]);
				}
			}
			HolesRelation[i] = temp;
		}
	}


	//统计条件筛选后的结果轮廓父轮廓的索引
	FatherIndexes.clear();
	for (int &element : this->Hierarchy_1) {
		if (element == -1) {
			FatherIndexes.push_back(-1);
		}
		else {
			FatherIndexes.push_back(indexmap[element]);
		}
	}

	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	start = static_cast<double>(getTickCount());


	int Contourssize = Contours.size();
	vector<double>  DoubleTemp = vector<double>(Contourssize, 0);
	vector<int>  IntTemp = vector<int>(Contourssize, 0);
	vector<cv::Rect>  RectTemp = vector<cv::Rect>(Contourssize, cv::Rect());
	vector<cv::RotatedRect>  RotatedRectTemp = vector<cv::RotatedRect>(Contourssize, cv::RotatedRect());
	vector<cv::Point2d>  Point2dTemp = vector<cv::Point2d>(Contourssize, cv::Point2d());
	vector<InsCircle> CircleTemp = vector<InsCircle>(Contourssize, InsCircle());
	//【4-1】
	this->Areas = DoubleTemp;
	this->Perimeters = DoubleTemp;
	this->NumChildrens = IntTemp;
	this->CenterMassXs = DoubleTemp;
	this->CenterMassYs = DoubleTemp;
	this->InertiaXs = DoubleTemp;
	this->InertiaYs = DoubleTemp;
	this->InertiaMins = DoubleTemp;
	this->InertiaMaxs = DoubleTemp;
	this->Elongations = DoubleTemp;
	this->Angles = DoubleTemp;
	this->ACircularitys = DoubleTemp;
	this->ACircularityRMSs = DoubleTemp;
	this->ImageBoundCenterXs = DoubleTemp;
	this->ImageBoundCenterYs = DoubleTemp;
	this->ImageBoundMinXs = DoubleTemp;
	this->ImageBoundMaxXs = DoubleTemp;
	this->ImageBoundMinYs = DoubleTemp;
	this->ImageBoundMaxYs = DoubleTemp;
	this->ImageBoundWidths = DoubleTemp;
	this->ImageBoundHeights = DoubleTemp;
	this->ImageBoundAspects = DoubleTemp;
	this->BoundCenterXs = DoubleTemp;
	this->BoundCenterYs = DoubleTemp;
	this->BoundWidths = DoubleTemp;
	this->BoundHeights = DoubleTemp;
	this->BoundAspects = DoubleTemp;
	this->ConnectivityLabels;
	//
	this->Rectangle1s = RectTemp;
	this->Rectangle2s = RotatedRectTemp;
	this->Centers = Point2dTemp;
	//【visionpro不支持，暂时不调用】
	this->Convexitys = DoubleTemp;
	this->MaxCircles = CircleTemp;
	this->MinCircles = CircleTemp;
	this->OuterRowCenters = DoubleTemp;
	this->OuterColumnCenters = DoubleTemp;
	this->OuterRadius = DoubleTemp;
	this->InnerRowCenters = DoubleTemp;
	this->InnerColumnCenters = DoubleTemp;
	this->InnerRadius = DoubleTemp;
	//
	this->IfSelectedContours = vector<int>(Contourssize, 1);
	//
	this->ContoursSelect = this->Contours;
	//
	this->ContoursSelectindex.clear();
	for (int i = 0; i < Contours.size(); i++) {
		//[1]轮廓在筛选算法中的选中情况
		this->ContoursSelectindex.push_back(i);
	}
	//
	this->SortContourIndexs = this->ContoursSelectindex;
	//
	time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	start = static_cast<double>(getTickCount());
	return true;
}










//bool BlobTools::GetContours(Mat& ImageThreshcut) {
//	//【1】异常退出
//	this->ContoursOri.clear();
//	this->HierarchyOri.clear();
//	//
//	this->Contours.clear();
//	//this->Hierarchy.clear();
//	this->Hierarchy_1.clear();
//	this->ContoursDisplay.clear();
//	//
//	this->ContoursAreaAllowedIndex.clear();
//
//	if (ImageThreshcut.data == nullptr) {
//		return false;
//	}
//
//
//	//【2】提取轮廓
//	double start = static_cast<double>(getTickCount());
//	double time1, time2, time3, time4, time5;
//
//
//	vector<double> contlengthstemp;
//	//vector<vector<int>> SonIndexsOri;
//
//
//	vector<int> type;
//	getcontourstool.GetContoursByRuns(ImageThreshcut, ContoursOri, contlengthstemp, type, this->HierarchyOri);   //,SonIndexsOri
//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	//
//	map<int, int> indexmap;
//	ConnectivityLabels.clear();
//	//vector<vector<int>> SonIndexsOri__;
//	//
//	for (int i = 0; i < this->ContoursOri.size(); i++) {
//		if (contlengthstemp[i] >= this->AreaMin) {
//			indexmap[i] = this->ContoursAreaAllowedIndex.size();
//			//
//			this->ContoursAreaAllowedIndex.push_back(i);
//			this->Contours.push_back(ContoursOri[i]);
//			this->ConnectivityLabels.push_back(type[i]);     //连通域特性这里已经得到了
//			this->Hierarchy_1.push_back(HierarchyOri[i]);      //父轮廓索引HierarchyOri[i][1]
//			//
//			//SonIndexsOri__.push_back(SonIndexsOri[i]);
//		}
//	}
//
//
//	//BlobsRelation.clear();
//	//HolesRelation.clear();
//	//for (int i = 0; i < SonIndexsOri__.size(); i++) {
//	//	if (this->ConnectivityLabels[i] == 1) {
//	//		//blob
//	//		vector<int> temp;
//	//		for (int j = 0; j < SonIndexsOri[i].size(); j++) {
//	//			temp.push_back(indexmap[SonIndexsOri[i][j]]);
//	//		}
//	//		BlobsRelation[i] = temp;
//	//	}
//	//	else {
//	//		//hole
//	//		vector<int> temp;
//	//		for (int j = 0; j < SonIndexsOri[i].size(); j++) {
//	//			temp.push_back(indexmap[SonIndexsOri[i][j]]);
//	//		}
//	//		HolesRelation[i] = temp;
//	//	}
//	//}
//
//
//	//统计条件筛选后的结果轮廓父轮廓的索引
//	FatherIndexes.clear();
//	for (int i = 0; i < this->Hierarchy_1.size(); i++) {
//		if (this->Hierarchy_1[i] == -1) {
//			FatherIndexes.push_back(-1);
//		}
//		else {
//			if (indexmap.count(this->Hierarchy_1[i]) == 1) {
//				FatherIndexes.push_back(indexmap[this->Hierarchy_1[i]]);
//			}
//			else {
//				FatherIndexes.push_back(-1);;
//			}
//		}
//	}
//
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//	////【3】提取blob属性
//	//BlobsRelation.clear();
//	//HolesRelation.clear();
//	//for (int i = 0; i < FatherIndexes.size(); i++) {
//	//	if (this->ConnectivityLabels[i] == 1 && FatherIndexes[i] != -1) {
//	//		//父轮廓是孔
//	//		if (HolesRelation.count(FatherIndexes[i])==1) {
//	//			HolesRelation[FatherIndexes[i]].push_back(i);
//	//		}
//	//		else {
//	//			HolesRelation[FatherIndexes[i]] = { i };
//	//		}
//
//	//	}
//	//	else if (this->ConnectivityLabels[i] == 0 && FatherIndexes[i] != -1) {
//	//		//父轮廓是blob
//	//		if (BlobsRelation.count(FatherIndexes[i]) == 1) {
//	//			BlobsRelation[FatherIndexes[i]].push_back(i);
//	//		}
//	//		else {
//	//			BlobsRelation[FatherIndexes[i]] = { i };
//	//		}
//	//	}
//	//}
//
//
//
//
//
//
//
//	BlobsRelation.clear();
//	HolesRelation.clear();
//	ConnectivityLabels.clear();
//	GetConnectionByContours(BlobsRelation, HolesRelation, ConnectivityLabels);
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//	//【4】属性初始化
//	////////////////////////////////////////////////////////////【处理方式1】
//	//【4-0】生成临时vector
//	int Contourssize = Contours.size();
//	vector<double>  DoubleTemp = vector<double>(Contourssize, 0);
//	vector<int>  IntTemp = vector<int>(Contourssize, 0);
//	vector<cv::Rect>  RectTemp = vector<cv::Rect>(Contourssize, cv::Rect());
//	vector<cv::RotatedRect>  RotatedRectTemp = vector<cv::RotatedRect>(Contourssize, cv::RotatedRect());
//	vector<cv::Point2d>  Point2dTemp = vector<cv::Point2d>(Contourssize, cv::Point2d());
//	vector<CircleIns> CircleTemp = vector<CircleIns>(Contourssize, CircleIns());
//	//【4-1】
//	this->Areas = DoubleTemp;
//	this->Lengths = DoubleTemp;
//	this->Circularitys = DoubleTemp;
//	this->Convexitys = DoubleTemp;
//	this->NumHoles = IntTemp;
//	this->AreaHoles = IntTemp;
//	this->BoundingLengths = IntTemp;
//	this->Rectangle1s = RectTemp;
//	this->Rectangle2s = RotatedRectTemp;
//	this->Centers = Point2dTemp;
//	this->MaxCircles = CircleTemp;
//	this->MinCircles = CircleTemp;
//	this->RowCenters = DoubleTemp;
//	this->ColumnCenters = DoubleTemp;
//	this->Rect1Width = DoubleTemp;
//	this->Rect1Height = DoubleTemp;
//	this->Rect1Row1 = DoubleTemp;
//	this->Rect1Column1 = DoubleTemp;
//	this->Rect1Row2 = DoubleTemp;
//	this->Rect1Column2 = DoubleTemp;
//	this->Rect2RowCenters = DoubleTemp;
//	this->Rect2ColumnCenters = DoubleTemp;
//	this->Rect2Phi = DoubleTemp;
//	this->Rect2Len1 = DoubleTemp;
//	this->Rect2Len2 = DoubleTemp;
//	this->OuterRowCenters = DoubleTemp;
//	this->OuterColumnCenters = DoubleTemp;
//	this->OuterRadius = DoubleTemp;
//	this->InnerRowCenters = DoubleTemp;
//	this->InnerColumnCenters = DoubleTemp;
//	this->InnerRadius = DoubleTemp;
//	//
//	this->ContoursSelect = this->Contours;
//	//
//	this->ContoursSelectindex.clear();
//	for (int i = 0; i < Contours.size(); i++) {
//		//[1]轮廓在筛选算法中的选中情况
//		this->ContoursSelectindex.push_back(i);
//	}
//
//	time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	return true;
//}













//
//bool InsBlob::GetContours_CV(Mat& ImageThreshcut) {
//	//【1】异常退出
//	this->ContoursOri.clear();
//	this->HierarchyOri.clear();
//	//
//	this->Contours.clear();
//	//this->Hierarchy.clear();
//	this->Hierarchy_1.clear();
//	this->ContoursDisplay.clear();
//	//
//	this->ContoursAreaAllowedIndex.clear();
//
//	if (ImageThreshcut.data == nullptr) {
//		return false;
//	}
//
//
//	//【2】提取轮廓
//	double start = static_cast<double>(getTickCount());
//	double time1, time2, time3, time4, time5;
//
//
//	vector<vector<cv::Point>> ContoursOri;
//	vector<double> contlengthstemp;
//	//
//	myFindContours_zy(ImageThreshcut, ContoursOri, contlengthstemp, this->HierarchyOri, RETR_TREE, CHAIN_APPROX_SIMPLE, Point(this->maskrect.x, this->maskrect.y));
//
//	//vector<int> type;
//	//getcontourstool.GetContoursByRuns(ImageThreshcut, ContoursOri, contlengthstemp, type, this->HierarchyOri);
//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	//
//	map<int, int> indexmap;
//	//
//	for (int i = 0; i < this->HierarchyOri.size(); i++) {
//		if (contlengthstemp[i] >= this->AreaMin) {
//			indexmap[i] = this->ContoursAreaAllowedIndex.size();
//			//
//			this->ContoursAreaAllowedIndex.push_back(i);
//			this->Contours.push_back(ContoursOri[i]);
//			//this->Hierarchy.push_back(HierarchyOri[i]);          //[下一个轮廓索引,父轮廓索引]
//			//
//			this->Hierarchy_1.push_back(HierarchyOri[i]);      //父轮廓索引HierarchyOri[i][1]
//		}
//	}
//
//
//
//	//统计条件筛选后的结果轮廓父轮廓的索引
//	FatherIndexes.clear();
//	for (int i = 0; i < this->Hierarchy_1.size(); i++) {
//		if (this->Hierarchy_1[i] == -1) {
//			FatherIndexes.push_back(-1);
//		}
//		else {
//			FatherIndexes.push_back(indexmap[this->Hierarchy_1[i]]);
//		}
//	}
//
//
//
//
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//	//【3】提取blob属性
//	//vector<vector<vector<cv::Point>>> Blobs, Holes;
//	//Blobs.clear();
//	//Holes.clear();
//	BlobsRelation.clear();
//	HolesRelation.clear();
//	ConnectivityLabels.clear();
//
//	GetConnectionByContours(BlobsRelation, HolesRelation, this->ConnectivityLabels);
//
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//	//【4】属性初始化
//	////////////////////////////////////////////////////////////【处理方式1】
//	//【4-0】生成临时vector
//	int Contourssize = Contours.size();
//	vector<double>  DoubleTemp = vector<double>(Contourssize, 0);
//	vector<int>  IntTemp = vector<int>(Contourssize, 0);
//	vector<cv::Rect>  RectTemp = vector<cv::Rect>(Contourssize, cv::Rect());
//	vector<cv::RotatedRect>  RotatedRectTemp = vector<cv::RotatedRect>(Contourssize, cv::RotatedRect());
//	vector<cv::Point2d>  Point2dTemp = vector<cv::Point2d>(Contourssize, cv::Point2d());
//	vector<InsCircle> CircleTemp = vector<InsCircle>(Contourssize, InsCircle());
//	//【4-1】
//	this->Areas = DoubleTemp;
//	this->Perimeters = DoubleTemp;
//	this->NumChildrens = IntTemp;
//	this->CenterMassXs = DoubleTemp;
//	this->CenterMassYs = DoubleTemp;
//	this->InertiaXs = DoubleTemp;
//	this->InertiaYs = DoubleTemp;
//	this->InertiaMins = DoubleTemp;
//	this->InertiaMaxs = DoubleTemp;
//	this->Elongations = DoubleTemp;
//	this->Angles = DoubleTemp;
//	this->ACircularitys = DoubleTemp;
//	this->ACircularityRMSs = DoubleTemp;
//	this->ImageBoundCenterXs = DoubleTemp;
//	this->ImageBoundCenterYs = DoubleTemp;
//	this->ImageBoundMinXs = DoubleTemp;
//	this->ImageBoundMaxXs = DoubleTemp;
//	this->ImageBoundMinYs = DoubleTemp;
//	this->ImageBoundMaxYs = DoubleTemp;
//	this->ImageBoundWidths = DoubleTemp;
//	this->ImageBoundHeights = DoubleTemp;
//	this->ImageBoundAspects = DoubleTemp;
//	this->BoundCenterXs = DoubleTemp;
//	this->BoundCenterYs = DoubleTemp;
//	this->BoundWidths = DoubleTemp;
//	this->BoundHeights = DoubleTemp;
//	this->BoundAspects = DoubleTemp;
//	this->ConnectivityLabels;
//	//
//	this->Rectangle1s = RectTemp;
//	this->Rectangle2s = RotatedRectTemp;
//	this->Centers = Point2dTemp;
//	//【visionpro不支持，暂时不调用】
//	this->Convexitys = DoubleTemp;
//	this->MaxCircles = CircleTemp;
//	this->MinCircles = CircleTemp;
//	this->OuterRowCenters = DoubleTemp;
//	this->OuterColumnCenters = DoubleTemp;
//	this->OuterRadius = DoubleTemp;
//	this->InnerRowCenters = DoubleTemp;
//	this->InnerColumnCenters = DoubleTemp;
//	this->InnerRadius = DoubleTemp;
//	//
//	this->IfSelectedContours = vector<int>(Contourssize, 1);
//	//
//	this->ContoursSelect = this->Contours;
//	//
//	this->ContoursSelectindex.clear();
//	for (int i = 0; i < Contours.size(); i++) {
//		//[1]轮廓在筛选算法中的选中情况
//		this->ContoursSelectindex.push_back(i);
//	}
//	//
//	this->SortContourIndexs = this->ContoursSelectindex;
//	//
//	time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//	return true;
//}
//















//【分割1】固定阈值分割出二值图像
bool InsBlob::ThresholdHardAbs_Double(Mat& ImageInput) {
	bool flag = thresholdhardabs(ImageInput,
		this->ThreshLow, this->ThreshHigh, 255, 0);
	if (flag == 0) {
		return false;
	}
	//
	return true;
}


//【分割1】固定阈值分割出二值图像（Polarity:1,提亮区，0，提暗区）
bool InsBlob::ThresholdHardAbs_Single(Mat& ImageInput) {
	bool flag;
	if (this->Polarity == 1) {   //Polarity == 1
		flag = thresholdhardabs(ImageInput, this->Thresh, 255, 255, 0);
	}
	else {
		flag = thresholdhardabs(ImageInput, 0, this->Thresh, 255, 0);
	}
	if (flag == 0) {
		return false;
	}
	//
	return true;
}



//【分割2】局部阈值分割分割出二值图像（flag:1,提高灰度，0，提低灰度）
bool InsBlob::DynThreshold(Mat& ImageInput) {
	bool Flag = dynthreshold(ImageInput, this->ksizeDyn, this->ThreDyn, this->Polarity, 255, 0);
	if (Flag == 0) {
		return false;
	}
	return true;
}




//【分割3】相对阈值分割（这个实现的有问题还需要再研究一下visionpro的取值）
bool InsBlob::ThresholdHardRela(Mat& ImageInput) {
	bool flag;
	flag = thresholdhardrela(ImageInput,
		this->TailPercentLeft, this->TailPercentRight, this->ThrePersent, this->Polarity, 255, 0);
	if (flag == 0) {
		return false;
	}
	return true;
}




//【分割4】动态阈值分割(OTSU)
bool InsBlob::ThresholdHardAuto(Mat& ImageInput) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	bool flag;
	flag = thresholdhardauto(ImageInput, this->TailPercentLeft,
		this->TailPercentRight, this->Polarity, 255, 0);
	//
	if (flag == 0) {
		return false;
	}
	return true;
}





//【private1】固定硬阈值分割
bool InsBlob::thresholdhardabs(const Mat& ImageInput, int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	if (ImageThresh.size() != this->ImageMaskCut.size() || ImageThresh.type() != this->ImageMaskCut.type()) {
		ImageThresh = Mat::zeros(this->ImageMaskCut.size(), this->ImageMaskCut.type());
	}
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}



	//【加速测试版】
	ThresholdTraverve_128(ImageInput, this->ImageMaskCut, ThreshLow, ThreshHigh, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);

	return true;
}




//【private2】固定局部阈值分割
//flag:1:高阈值  0：低阈值
bool InsBlob::dynthreshold(const Mat& ImageInput, int ksize, int Thresh, int flag, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1 || ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//ksize防呆
	if (ksize <= 0) {
		ksize = 1;
	}
	if (ksize > min(ImageInput.cols, ImageInput.rows)) {
		ksize = min(ImageInput.cols, ImageInput.rows);
	}
	if (ksize % 2 == 0) {
		ksize -= 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}


	//均值滤波
	if (ksize < 0) {
		ksize = 4;
	}
	else if (ksize % 2 == 1) {
		ksize += 1;
	}
	Mat ImageblurCut;
	//blur(ImageInput, Imageblur, Size(ksize, ksize));
	Mat temp = ImageInput(this->maskrect.Trans()).clone();
	this->IM_BoxBlur(temp, ImageblurCut, ksize);
	//
	Mat Imageblur = Mat(ImageInput.size(), ImageInput.type());
	ImageblurCut.copyTo(Imageblur(this->maskrect.Trans()));

	//

	//动态阈值
	if (flag == 1) {
		Mat ImageSub = ImageInput - Imageblur;

		//【加速测试版】
		int ThreshLowDyn = Thresh;
		int ThreshHighDyn = 255;
		ThresholdTraverve_128(ImageSub, this->ImageMaskCut, ThreshLowDyn, ThreshHighDyn, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);

		return true;
	}
	else {
		Mat ImageSub = Imageblur - ImageInput;

		//【加速测试版】
		int ThreshLowDyn = Thresh;
		int ThreshHighDyn = 255;
		ThresholdTraverve_128(ImageSub, this->ImageMaskCut, ThreshLowDyn, ThreshHighDyn, this->offsetMaskCut_x, this->offsetMaskCut_y, GrayFg, GrayBg);

		return true;
	}
	return true;
}




//【private3】固定相对阈值分割
bool InsBlob::thresholdhardrela(const Mat& ImageInput, double TailPercentLeft, double TailPercentRight,
	double ThrePersent, int Polarity, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//相对阈值防呆
	if (ThrePersent < 0) {
		ThrePersent = 0;
	}
	else if (ThrePersent > 1) {
		ThrePersent = 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//计算高低尾阈值
	int ThreshLowTail = -1, ThreshHighTail = -1, ThreshTail = -1;
	vector<int> hist(256, 0);
	int nums = 0;
	//
	int rowstart = max(0, this->offsetMaskCut_y);
	int rowend = min(ImageInput.rows, int(this->maskrect.y + this->maskrect.height));
	int colstart = max(0, this->offsetMaskCut_x);
	int colend = min(ImageInput.cols, int(this->maskrect.x + this->maskrect.width));
	//
	for (int r = rowstart; r < rowend; r++) {
		const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
		const uchar* ptr_ImageMask = ImageMaskCut.ptr<uchar>(r - this->offsetMaskCut_y);
		for (int c = colstart; c < colend; c++) {
			if (ptr_ImageMask[c - this->offsetMaskCut_x] != 0) {
				hist[ptr_ImageInput[c]] += 1;
				nums += 1;
			}
		}
	}
	//
	int ThreshLowIndex = int(nums*this->TailPercentLeft);
	int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
	int count = 0;
	for (int i = 0; i < hist.size(); i++) {
		count += hist[i];
		if (count >= ThreshLowIndex && ThreshLowTail == -1) {
			ThreshLowTail = i;
			continue;
		}
		if (count >= ThreshHighIndex && ThreshHighTail == -1) {
			ThreshHighTail = i;
			continue;
		}
		if (ThreshHighTail != -1 && ThreshLowTail != -1 && ThreshTail != -1) {
			break;
		}
	}
	ThreshTail = ThreshLowTail + (ThreshHighTail - ThreshLowTail)* this->ThrePersent;
	int ThreshLowhardrela = 0, ThreshHighhardrela = 255;
	if (Polarity == 1) {
		//提白块
		ThreshLowhardrela = ThreshTail;
		ThreshHighhardrela = 255;
	}
	else {
		//提黑块
		ThreshLowhardrela = 0;
		ThreshHighhardrela = ThreshTail;
	}



	//【加速测试版】
	ThresholdTraverve_Tail_128(ImageInput, this->ImageMaskCut, ThreshLowhardrela, ThreshHighhardrela, this->offsetMaskCut_x, this->offsetMaskCut_y, ThreshLowTail, ThreshHighTail,
		GrayFg, GrayBg);




	return true;
}



//【private4】固定自动阈值分割
bool InsBlob::thresholdhardauto(const Mat& ImageInput,
	double TailPercentLeft, double TailPercentRight, int Polarity,
	int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}

	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//
	//计算高低阈值
	int ThreshLowTail = -1, ThreshHighTail = -1;
	vector<int> hist(256, 0);
	int nums = 0;
	//
	int rowstart = max(0, this->offsetMaskCut_y);
	int rowend = min(ImageInput.rows, int(this->maskrect.y + this->maskrect.height));
	int colstart = max(0, this->offsetMaskCut_x);
	int colend = min(ImageInput.cols,int( this->maskrect.x + this->maskrect.width));
	//
	for (int r = rowstart; r < rowend; r++) {
		const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
		const uchar* ptr_ImageMask = ImageMaskCut.ptr<uchar>(r - this->offsetMaskCut_y);
		for (int c = colstart; c < colend; c++) {
			if (ptr_ImageMask[c - this->offsetMaskCut_x] != 0) {
				hist[ImageInput.at<uchar>(r, c)] += 1;
				nums += 1;
			}

		}
	}
	int ThreshLowIndex = int(nums*this->TailPercentLeft);
	int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
	int count = 0;
	for (int i = 0; i < hist.size(); i++) {
		count += hist[i];
		if (count >= ThreshLowIndex && ThreshLowTail == -1) {
			ThreshLowTail = i;
			continue;
		}
		if (count >= ThreshHighIndex && ThreshHighTail == -1) {
			ThreshHighTail = i;
			continue;
		}
		if (ThreshHighTail != -1 && ThreshLowTail != -1) {
			break;
		}
	}
	//计算otsu阈值
	//CountIterationThresh/CountOstuThresh
	uchar ThreshAuto = CountOstuThresh(ImageInput);

	int ThreshLowauto = 0, ThreshHighauto = 255;
	if (Polarity == 1) {
		//提白块
		ThreshLowauto = ThreshAuto;
		ThreshHighauto = 255;
	}
	else {
		//提黑块
		ThreshLowauto = 0;
		ThreshHighauto = ThreshAuto;
	}


	//开始执行固定阈值分割
	//【加速测试版】
	ThresholdTraverve_Tail_128(ImageInput, this->ImageMaskCut, ThreshLowauto, ThreshHighauto, this->offsetMaskCut_x, this->offsetMaskCut_y, ThreshLowTail, ThreshHighTail,
		GrayFg, GrayBg);
	
	return true;
}




////////////////////////////////////////////////////////////////////////////////nomask


//【分割1】固定阈值分割出二值图像
bool InsBlob::ThresholdHardAbs_Double_nomask(Mat& ImageInput) {
	bool flag = thresholdhardabs_nomask(ImageInput,
		this->ThreshLow, this->ThreshHigh, 255, 0);
	if (flag == 0) {
		return false;
	}
	//
	return true;
}


//【分割1】固定阈值分割出二值图像（Polarity:1,提亮区，0，提暗区）
bool InsBlob::ThresholdHardAbs_Single_nomask(Mat& ImageInput) {
	bool flag;
	if (this->Polarity == 1) {   //Polarity == 1
		flag = thresholdhardabs_nomask(ImageInput, this->Thresh, 255, 255, 0);
	}
	else {
		flag = thresholdhardabs_nomask(ImageInput, 0, this->Thresh, 255, 0);
	}
	if (flag == 0) {
		return false;
	}
	//
	return true;
}



//【分割2】局部阈值分割分割出二值图像（flag:1,提高灰度，0，提低灰度）
bool InsBlob::DynThreshold_nomask(Mat& ImageInput) {
	bool Flag = dynthreshold_nomask(ImageInput, this->ksizeDyn, this->ThreDyn, this->Polarity, 255, 0);
	if (Flag == 0) {
		return false;
	}
	return true;
}




//【分割3】相对阈值分割（这个实现的有问题还需要再研究一下visionpro的取值）
bool InsBlob::ThresholdHardRela_nomask(Mat& ImageInput) {
	bool flag;
	flag = thresholdhardrela_nomask(ImageInput,
		this->TailPercentLeft, this->TailPercentRight, this->ThrePersent, this->Polarity, 255, 0);
	if (flag == 0) {
		return false;
	}
	return true;
}




//【分割4】动态阈值分割(OTSU)
bool InsBlob::ThresholdHardAuto_nomask(Mat& ImageInput) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	bool flag;
	flag = thresholdhardauto_nomask(ImageInput, this->TailPercentLeft,
		this->TailPercentRight, this->Polarity, 255, 0);
	//
	if (flag == 0) {
		return false;
	}
	return true;
}










//【private1】固定硬阈值分割
bool InsBlob::thresholdhardabs_nomask(const Mat& ImageInput, int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}



	//【加速测试版】
	ThresholdTraverve_128_nomask(ImageInput, ThreshLow, ThreshHigh,  GrayFg, GrayBg);

	return true;
}




//【private2】固定局部阈值分割
//flag:1:高阈值  0：低阈值
bool InsBlob::dynthreshold_nomask(const Mat& ImageInput, int ksize, int Thresh, int flag, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1 || ImageInput.rows == 0 || ImageInput.cols == 0) {
		return false;
	}
	//ksize防呆
	if (ksize <= 0) {
		ksize = 1;
	}
	if (ksize > min(ImageInput.cols, ImageInput.rows)) {
		ksize = min(ImageInput.cols, ImageInput.rows);
	}
	if (ksize % 2 == 0) {
		ksize -= 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}


	//均值滤波
	if (ksize < 0) {
		ksize = 4;
	}
	else if (ksize % 2 == 1) {
		ksize += 1;
	}
	Mat ImageblurCut;
	this->IM_BoxBlur(ImageInput, ImageblurCut, ksize);
	//
	Mat Imageblur = Mat(ImageInput.size(), ImageInput.type());
	ImageblurCut.copyTo(Imageblur(this->maskrect.Trans()));

	//

	//动态阈值
	if (flag == 1) {
		Mat ImageSub = ImageInput - Imageblur;

		//【加速测试版】
		int ThreshLowDyn = Thresh;
		int ThreshHighDyn = 255;
		ThresholdTraverve_128_nomask(ImageSub,  ThreshLowDyn, ThreshHighDyn,  GrayFg, GrayBg);

		return true;
	}
	else {
		Mat ImageSub = Imageblur - ImageInput;

		//【加速测试版】
		int ThreshLowDyn = Thresh;
		int ThreshHighDyn = 255;
		ThresholdTraverve_128_nomask(ImageSub, ThreshLowDyn, ThreshHighDyn,  GrayFg, GrayBg);

		return true;
	}
	return true;
}




//【private3】固定相对阈值分割
bool InsBlob::thresholdhardrela_nomask(const Mat& ImageInput, double TailPercentLeft, double TailPercentRight,
	double ThrePersent, int Polarity, int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}
	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//相对阈值防呆
	if (ThrePersent < 0) {
		ThrePersent = 0;
	}
	else if (ThrePersent > 1) {
		ThrePersent = 1;
	}
	//
	if (GrayFg > 255) {
		GrayFg = 255;
	}
	if (GrayFg < 0) {
		GrayFg = 0;
	}
	if (GrayBg > 255) {
		GrayBg = 255;
	}
	if (GrayBg < 0) {
		GrayBg = 0;
	}
	//
	if (ImageThresh.size() != ImageInput.size() || ImageThresh.type() != ImageInput.type()) {
		ImageThresh = Mat::zeros(ImageInput.size(), ImageInput.type());
	}
	//计算高低尾阈值
	int ThreshLowTail = -1, ThreshHighTail = -1, ThreshTail = -1;
	vector<int> hist(256, 0);
	int nums = 0;
	//
	int rowstart =0;
	int rowend = ImageInput.rows;
	int colstart =0;
	int colend =ImageInput.cols;
	//
	for (int r = rowstart; r < rowend; r++) {
		const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
		for (int c = colstart; c < colend; c++) {
			hist[ptr_ImageInput[c]] += 1;
			nums += 1;
		}
	}
	//
	int ThreshLowIndex = int(nums*this->TailPercentLeft);
	int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
	int count = 0;
	for (int i = 0; i < hist.size(); i++) {
		count += hist[i];
		if (count >= ThreshLowIndex && ThreshLowTail == -1) {
			ThreshLowTail = i;
			continue;
		}
		if (count >= ThreshHighIndex && ThreshHighTail == -1) {
			ThreshHighTail = i;
			continue;
		}
		if (ThreshHighTail != -1 && ThreshLowTail != -1 && ThreshTail != -1) {
			break;
		}
	}
	ThreshTail = ThreshLowTail + (ThreshHighTail - ThreshLowTail)* this->ThrePersent;
	int ThreshLowhardrela = 0, ThreshHighhardrela = 255;
	if (Polarity == 1) {
		//提白块
		ThreshLowhardrela = ThreshTail;
		ThreshHighhardrela = 255;
	}
	else {
		//提黑块
		ThreshLowhardrela = 0;
		ThreshHighhardrela = ThreshTail;
	}



	//【加速测试版】
	ThresholdTraverve_Tail_128_nomask(ImageInput,ThreshLowhardrela, ThreshHighhardrela, ThreshLowTail, ThreshHighTail,
		GrayFg, GrayBg);


	return true;
}



//【private4】固定自动阈值分割
bool InsBlob::thresholdhardauto_nomask(const Mat& ImageInput,
	double TailPercentLeft, double TailPercentRight, int Polarity,
	int GrayFg, int GrayBg) {
	if (ImageInput.channels() != 1) {
		return false;
	}

	//高低尾防呆
	if (TailPercentLeft + TailPercentRight > 1) {
		TailPercentRight = 1 - TailPercentLeft;
	}
	//
	if (ImageThresh.size() != ImageInput.size() || ImageThresh.type() != ImageInput.type()) {
		ImageThresh = Mat::zeros(ImageInput.size(), ImageInput.type());
	}
	//计算高低阈值
	int ThreshLowTail = -1, ThreshHighTail = -1;
	vector<int> hist(256, 0);
	int nums = 0;
	//
	int rowstart = 0;
	int rowend = ImageInput.rows;
	int colstart = 0;
	int colend = ImageInput.cols;
	//
	for (int r = rowstart; r < rowend; r++) {
		const uchar* ptr_ImageInput = ImageInput.ptr<uchar>(r);
		for (int c = colstart; c < colend; c++) {
			hist[ImageInput.at<uchar>(r, c)] += 1;
			nums += 1;

		}
	}
	int ThreshLowIndex = int(nums*this->TailPercentLeft);
	int ThreshHighIndex = int(nums*(1 - this->TailPercentRight));
	int count = 0;
	for (int i = 0; i < hist.size(); i++) {
		count += hist[i];
		if (count >= ThreshLowIndex && ThreshLowTail == -1) {
			ThreshLowTail = i;
			continue;
		}
		if (count >= ThreshHighIndex && ThreshHighTail == -1) {
			ThreshHighTail = i;
			continue;
		}
		if (ThreshHighTail != -1 && ThreshLowTail != -1) {
			break;
		}
	}
	//计算otsu阈值
	//CountIterationThresh/CountOstuThresh
	uchar ThreshAuto = CountOstuThresh(ImageInput);

	int ThreshLowauto = 0, ThreshHighauto = 255;
	if (Polarity == 1) {
		//提白块
		ThreshLowauto = ThreshAuto;
		ThreshHighauto = 255;
	}
	else {
		//提黑块
		ThreshLowauto = 0;
		ThreshHighauto = ThreshAuto;
	}






	//开始执行固定阈值分割
	//【加速测试版】
	ThresholdTraverve_Tail_128_nomask(ImageInput,  ThreshLowauto, ThreshHighauto,  ThreshLowTail, ThreshHighTail,
		GrayFg, GrayBg);

	return true;
}








////////////////////////////////////////////////////自动计算阈值

//【private--计算ostu阈值】
uchar InsBlob::CountOstuThresh(const Mat& image)
{
	if (image.cols <= 0 || image.rows <= 0) {
		return -1;
	}
	int size = image.cols*image.rows;
	int i;
	unsigned char threshold = 0;                        //阈值
	float variance = 0;                                 //类间方差
	float maxvariance = 0;                              //最大方差
	float k = 0;
	float w1 = 0;                                       //背景像素比例
	float u1 = 0;                                       //背景平均灰度
	float u0 = 0;                                       //图像的平均灰度
	float histogram[256] = { 0 };                         //直方图
	//
	for (i = 0; i < size; i++) {
		histogram[*(image.data + i)]++;                      //像素直方图
	}
	//
	for (i = 0; i < 256; i++) {
		histogram[i] /= size;                           //比例直方图
		u0 += histogram[i] * i;                           //计算图像平均灰度
	}
	//
	for (i = 0; i < 256; i++) {
		w1 += histogram[i];                             //背景比例
		k += i * histogram[i];
		u1 = k / w1;                                    //背景平均灰度
		variance = w1 / (1 - w1)*(u1 - u0)*(u1 - u0);           //求方差
		if (variance > maxvariance) {
			maxvariance = variance;
			threshold = i;                              //将最大g相应的i值作为图像的全局阈值
		}
	}

	return threshold;
}



//【private--计算迭代阈值】
uchar InsBlob::CountIterationThresh(const Mat& image)
{
	int width = image.cols;
	int height = image.rows;
	int hisData[256] = { 0 };
	for (int j = 0; j < height; j++)
	{
		const uchar* data = image.ptr<uchar>(j);
		for (int i = 0; i < width; i++)
			hisData[data[i]]++;
	}

	int T0 = 0;
	for (int i = 0; i < 256; i++)
	{
		T0 += i * hisData[i];
	}
	T0 /= width * height;

	int T1 = 0, T2 = 0;
	int num1 = 0, num2 = 0;
	int T = 0;
	while (1)
	{
		for (int i = 0; i < T0 + 1; i++)
		{
			T1 += i * hisData[i];
			num1 += hisData[i];
		}
		if (num1 == 0)
			continue;
		for (int i = T0 + 1; i < 256; i++)
		{
			T2 += i * hisData[i];
			num2 += hisData[i];
		}
		if (num2 == 0)
			continue;

		T = (T1 / num1 + T2 / num2) / 2;

		if (T == T0)
			break;
		else
			T0 = T;
	}

	return T;
}






////////////////////////////////////////////////////遍历


//【private--不支持高低尾--sse遍历】
void InsBlob::ThresholdTraverve_128(const Mat& ImageInput, const Mat& ImageMaskCut,
	int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int GrayFg, int GrayBg) {

	this->fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个8位无符号整数
	this->foresrli = _mm_srli_epi16(fore, 8);
	this->back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个8位无符号整数
	this->backsrli = _mm_srli_epi16(back, 8);
	this->threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数
	this->threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个8位无符号整数
	//
	ImageThresh = Mat(ImageMaskCut.size(), ImageMaskCut.type(), GrayBg);
	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, ImageInput.rows); r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
		//128,每次处理16个像素
		int c;
		for (c = offset_mask_x; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols) - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + c - offset_mask_x));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否小于低阈值（小于低阈值为255，大于低阈值为0）
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow), threshlow), zeros));   //_mm_cmpgt_epi8
			//是否大于高阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh), threshhigh), zeros));
			__m128i result_flag = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//[2-2]前景设为fore，背景设为back
			__m128i p1aL_result = _mm_blendv_epi8(back, fore, result_flag);
			//[3]前景设为fore，背景设为back，mask外设为back
			__m128i result = _mm_blendv_epi8( back, p1aL_result, _mm_slli_epi16(p1aL_mask,7));
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c - offset_mask_x), result);

		}
		//补齐处理图像剩余几列数据
		for (; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols); c += 1)
		{
			if (*(imagemask_data_r + c - offset_mask_x)) {
				if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
				}
				else {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
				}
			}
			else {
				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
			}
		}
	}
}




//【private--支持高低尾--sse遍历】
void InsBlob::ThresholdTraverve_Tail_128(const Mat& ImageInput, const Mat& ImageMaskCut, int ThreshLow, int ThreshHigh, int offset_mask_x, int offset_mask_y, int ThreshLowTail, int ThreshHighTail,
	int GrayFg, int GrayBg) {

	this->fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	this->foresrli = _mm_srli_epi16(fore, 8);
	this->back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	this->backsrli = _mm_srli_epi16(back, 8);
	//
	__m128i threshlowTail = _mm_set_epi8(ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail); // 16个16位无符号整数
	__m128i threshhighTail = _mm_set_epi8(ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail); // 16个16位无符号整数
	//__m128i thresh = _mm_set_epi8(ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold,
	//	ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold,
	//	ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold,
	//	ThreshThreshold, ThreshThreshold, ThreshThreshold, ThreshThreshold); // 16个16位无符号整数
	////

	__m128i threshlow_128 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	//
	__m128i threshhigh_128 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	ImageThresh = Mat(ImageMaskCut.size(), ImageMaskCut.type(), GrayBg);
	//
	for (int r = offset_mask_y; r < min(offset_mask_y + ImageMaskCut.rows, ImageInput.rows); r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		const uchar* imagemask_data_r = ImageMaskCut.ptr<uchar>(r - offset_mask_y);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r - offset_mask_y);
		//128,每次处理16个像素
		int c;
		for (c = offset_mask_x; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols) - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(imagemask_data_r + c - offset_mask_x));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否大于低尾阈值并小于高尾阈值
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlowTail), threshlowTail), zeros));   //_mm_cmpgt_epi8
			//是否大于高尾阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhighTail), threshhighTail), zeros));
			__m128i result_flag1 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//是否大于低阈值并且小于高阈值
			__m128i result_temp30 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow_128), threshlow_128), zeros));   //_mm_cmpgt_epi8
			__m128i result_temp40 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh_128), threshhigh_128), zeros));
			__m128i result_flag2 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp30), _mm_sub_epi8(fuone_128_8, result_temp40));
			//上面两个条件同时满足为前景
			__m128i result_flag = _mm_and_si128(result_flag1, result_flag2);
			//[2-2]前景设为fore，背景设为back
			__m128i p1aL_result = _mm_blendv_epi8(back, fore, result_flag);
			//[3]前景设为fore，背景设为back，mask外设为back
			__m128i result = _mm_blendv_epi8(back, p1aL_result, _mm_slli_epi16(p1aL_mask,7));
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c - offset_mask_x), result);

		}
		//补齐处理图像剩余几列数据
		for (; c < min(offset_mask_x + ImageMaskCut.cols, ImageInput.cols); c += 1)
		{
			if (*(imagemask_data_r + c - offset_mask_x)) {
				if (*(imageinput_data_r + c) < ThreshLowTail || *(imageinput_data_r + c) > ThreshHighTail) {
					*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
				}
				else {
					if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
						*(ptr_ImageThresh_r + c - offset_mask_x) = GrayFg;
					}
					else {
						*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
					}
				}
			}
			else {
				*(ptr_ImageThresh_r + c - offset_mask_x) = GrayBg;
			}
		}
	}
}





void InsBlob::ThresholdTraverve_128_nomask(const Mat& ImageInput, 
	int ThreshLow, int ThreshHigh, int GrayFg, int GrayBg) {

	this->fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个8位无符号整数
	this->foresrli = _mm_srli_epi16(fore, 8);
	this->back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个8位无符号整数
	this->backsrli = _mm_srli_epi16(back, 8);
	this->threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个8位无符号整数
	this->threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个8位无符号整数
	//
	ImageThresh = Mat(ImageInput.size(), ImageInput.type(), GrayBg);
	for (int r = 0; r <  ImageInput.rows; r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//128,每次处理16个像素
		int c;
		for (c = 0; c <  ImageInput.cols - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否小于低阈值（小于低阈值为255，大于低阈值为0）
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow), threshlow), zeros));   //_mm_cmpgt_epi8
			//是否大于高阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh), threshhigh), zeros));
			__m128i result_flag = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//[2-2]前景设为fore，背景设为back
			__m128i result = _mm_blendv_epi8(back, fore, result_flag);
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c ), result);

		}
		//补齐处理图像剩余几列数据
		for (; c <  ImageInput.cols; c += 1)
		{
			if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
				*(ptr_ImageThresh_r + c) = GrayFg;
			}
			else {
				*(ptr_ImageThresh_r + c) = GrayBg;
			}
		}
	}
}




//【private--支持高低尾--sse遍历】
void InsBlob::ThresholdTraverve_Tail_128_nomask(const Mat& ImageInput, int ThreshLow, int ThreshHigh,  int ThreshLowTail, int ThreshHighTail,
	int GrayFg, int GrayBg) {

	this->fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg,
		GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	this->foresrli = _mm_srli_epi16(fore, 8);
	this->back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg,
		GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	this->backsrli = _mm_srli_epi16(back, 8);
	//
	__m128i threshlowTail = _mm_set_epi8(ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail,
		ThreshLowTail, ThreshLowTail, ThreshLowTail, ThreshLowTail); // 16个16位无符号整数
	__m128i threshhighTail = _mm_set_epi8(ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail,
		ThreshHighTail, ThreshHighTail, ThreshHighTail, ThreshHighTail); // 16个16位无符号整数
	////

	__m128i threshlow_128 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	//
	__m128i threshhigh_128 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	ImageThresh = Mat(ImageInput.size(), CV_8UC1, GrayBg);
	//
	for (int r = 0; r < ImageInput.rows; r++) {
		const uchar* imageinput_data_r = ImageInput.ptr<uchar>(r);
		uchar* ptr_ImageThresh_r = ImageThresh.ptr<uchar>(r);
		//128,每次处理16个像素
		int c;
		for (c = 0; c <  ImageInput.cols - 15; c += 16) {
			//[1]读入数据(Input和Mask)
			__m128i p1aL_input = _mm_loadu_si128((__m128i *)(imageinput_data_r + c));
			//[2]全图阈值分割，前景赋fg，背景赋bg
			//[2-1]
			//是否大于低尾阈值并小于高尾阈值
			__m128i result_temp10 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlowTail), threshlowTail), zeros));   //_mm_cmpgt_epi8
			//是否大于高尾阈值（大于高阈值为255，小于高阈值为0）
			__m128i result_temp20 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhighTail), threshhighTail), zeros));
			__m128i result_flag1 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp10), _mm_sub_epi8(fuone_128_8, result_temp20));
			//是否大于低阈值并且小于高阈值
			__m128i result_temp30 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_min_epu8(p1aL_input, threshlow_128), threshlow_128), zeros));   //_mm_cmpgt_epi8
			__m128i result_temp40 = _mm_sub_epi8(fuone_128_8, _mm_cmpeq_epi8(_mm_subs_epi8(_mm_max_epu8(p1aL_input, threshhigh_128), threshhigh_128), zeros));
			__m128i result_flag2 = _mm_and_si128(_mm_sub_epi8(fuone_128_8, result_temp30), _mm_sub_epi8(fuone_128_8, result_temp40));
			//上面两个条件同时满足为前景
			__m128i result_flag = _mm_and_si128(result_flag1, result_flag2);
			//[2-2]前景设为fore，背景设为back
			__m128i result = _mm_blendv_epi8(back, fore, result_flag);
			//[4]保存结果
			_mm_storeu_si128((__m128i *)(ptr_ImageThresh_r + c ), result);

		}
		//补齐处理图像剩余几列数据
		for (; c <  ImageInput.cols; c += 1)
		{
			if (*(imageinput_data_r + c) < ThreshLowTail || *(imageinput_data_r + c) > ThreshHighTail) {
				*(ptr_ImageThresh_r + c ) = GrayBg;
			}
			else {
				if (*(imageinput_data_r + c) >= ThreshLow && *(imageinput_data_r + c) <= ThreshHigh) {
					*(ptr_ImageThresh_r + c ) = GrayFg;
				}
				else {
					*(ptr_ImageThresh_r + c) = GrayBg;
				}
			}
		}
	}
}

