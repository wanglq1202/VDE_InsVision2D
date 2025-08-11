#include"pch.h"
#include"InsBlobConnection.h"



InsBlobConnectionVPro::InsBlobConnectionVPro() {
	this->ProcessingTime = 0;
	//
	this->ThresholdType = 1;
	//
	this->Thresh = 128;
	this->Polarity = 1;
	//
	this->ThreshLow = 0;
	this->ThreshHigh = 255;
	//
	this->ThreDyn = 5;
	this->ksizeDyn = 5;
	//
	this->TailPercentLeft = 0;
	this->TailPercentRight = 1;
	this->ThrePersent = 0.5;
	//
	this->morphologylist.clear();
	//
	vector<int> tempflag(20, 0);
	this->flagFeatures = tempflag;
	this->flagCountFeatures = tempflag;
	vector<double> tempvalue(20, 0);
	this->selectFeaturesLow = tempvalue;
	this->selectFeaturesHigh = tempvalue;
	//
	this->AreaMin = 0;
	this->MaxResultsNum = 0;
	//
	threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	this->angleBoundingbox = 0.0;
}


InsBlobConnectionVPro::InsBlobConnectionVPro(ParamNamesBlobVPro params) {
	this->ProcessingTime = 0;
	//
	this->ThresholdType = params.ThresholdType_Blob;
	//
	this->Thresh = params.Thresh_Blob;
	//
	this->Polarity = params.Polarity_Blob;
	if (this->Polarity != 0) {
		this->Polarity = 1;
	}
	else {
		this->Polarity = 0;
	}
	//
	this->ThreshLow = params.ThreshLow_Blob;
	this->ThreshHigh = params.ThreshHigh_Blob;
	//
	this->ThreDyn = params.ThreDyn_Blob;
	this->ksizeDyn = params.ksizeDyn_Blob;
	if (this->ksizeDyn > 1000) {
		this->ksizeDyn = 1000;
	}
	if (this->ksizeDyn < 1) {
		this->ksizeDyn = 1;
	}
	//
	this->TailPercentLeft = params.TailPercentLeft_Blob;
	if (this->TailPercentLeft > 1) {
		this->TailPercentLeft = 1;
	}
	if (this->TailPercentLeft < 0) {
		this->TailPercentLeft = 0;
	}
	//
	this->TailPercentRight = params.TailPercentRight_Blob;
	if (this->TailPercentRight > 1) {
		this->TailPercentRight = 1;
	}
	if (this->TailPercentRight < 0) {
		this->TailPercentRight = 0;
	}
	//
	this->ThrePersent = params.ThrePersent_Blob;
	if (this->ThrePersent > 1) {
		this->ThrePersent = 1;
	}
	if (this->ThrePersent < 0) {
		this->ThrePersent = 0;
	}
	//
	this->morphologylist.clear();
	for (int i = 0; i < params.morphologylistlength_Blob; i++) {
		this->morphologylist.push_back(params.morphologylist_Blob[i]);
	}
	//
	this->flagFeatures.clear();
	this->flagCountFeatures.clear();
	this->selectFeaturesLow.clear();
	this->selectFeaturesHigh.clear();
	for (int i = 0; i < params.flagFeatureslength_Blob; i++) {
		this->flagFeatures.push_back(params.flagFeatures_Blob[i]);
		this->flagCountFeatures.push_back(params.flagCountFeatures_Blob[i]);
		this->selectFeaturesLow.push_back(params.selectFeaturesLow_Blob[i]);
		this->selectFeaturesHigh.push_back(params.selectFeaturesHigh_Blob[i]);
	}
	//
	this->AreaMin = max(0, params.AreaMin_Blob);
	this->MaxResultsNum = params.MaxResultsNum_Blob;
	//
	threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	this->angleBoundingbox = params.AngleBoundingbox_Blob;
}



void InsBlobConnectionVPro::SetParameters(ParamNamesBlobVPro params) {
	double start, time;
	start = static_cast<double>(cv::getTickCount());


	this->ThresholdType = params.ThresholdType_Blob;
	//
	this->Thresh = params.Thresh_Blob;
	//
	this->Polarity = params.Polarity_Blob;
	if (this->Polarity != 0) {
		this->Polarity = 1;
	}
	else {
		this->Polarity = 0;
	}
	//
	this->ThreshLow = params.ThreshLow_Blob;
	this->ThreshHigh = params.ThreshHigh_Blob;
	//
	this->ThreDyn = params.ThreDyn_Blob;
	this->ksizeDyn = params.ksizeDyn_Blob;
	if (this->ksizeDyn > 1000) {
		this->ksizeDyn = 1000;
	}
	if (this->ksizeDyn < 1) {
		this->ksizeDyn = 1;
	}
	//
	this->TailPercentLeft = params.TailPercentLeft_Blob;
	if (this->TailPercentLeft > 1) {
		this->TailPercentLeft = 1;
	}
	if (this->TailPercentLeft < 0) {
		this->TailPercentLeft = 0;
	}
	//
	this->TailPercentRight = params.TailPercentRight_Blob;
	if (this->TailPercentRight > 1) {
		this->TailPercentRight = 1;
	}
	if (this->TailPercentRight < 0) {
		this->TailPercentRight = 0;
	}
	//
	this->ThrePersent = params.ThrePersent_Blob;
	if (this->ThrePersent > 1) {
		this->ThrePersent = 1;
	}
	if (this->ThrePersent < 0) {
		this->ThrePersent = 0;
	}
	//
	this->morphologylist.clear();
	for (int i = 0; i < params.morphologylistlength_Blob; i++) {
		this->morphologylist.push_back(params.morphologylist_Blob[i]);
	}
	//
	this->flagFeatures.clear();
	this->flagCountFeatures.clear();
	this->selectFeaturesLow.clear();
	this->selectFeaturesHigh.clear();
	for (int i = 0; i < params.flagFeatureslength_Blob; i++) {
		this->flagFeatures.push_back(params.flagFeatures_Blob[i]);
		this->flagCountFeatures.push_back(params.flagCountFeatures_Blob[i]);
		this->selectFeaturesLow.push_back(params.selectFeaturesLow_Blob[i]);
		this->selectFeaturesHigh.push_back(params.selectFeaturesHigh_Blob[i]);
	}
	//
	this->AreaMin = max(0, params.AreaMin_Blob);
	this->MaxResultsNum = params.MaxResultsNum_Blob;
	//
	threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	this->angleBoundingbox = params.AngleBoundingbox_Blob;
	return;
}




//【获取轮廓1】获取轮廓信息
bool InsBlobConnectionVPro::GetContours(cv::Mat& ImageThreshcut) {
	//【1】异常退出
	this->ContoursOri.clear();
	this->HierarchyOri.clear();
	this->ContoursboundingOri.clear();
	//
	this->Contours.clear();
	this->Hierarchy_1.clear();
	this->Contoursbounding.clear();
	//


	if (ImageThreshcut.data == nullptr) {
		return false;
	}


	//【2】提取轮廓
	start_ = static_cast<double>(cv::getTickCount());


	vector<double> areastemp;
	vector<vector<int>> SonIndexsOri;


	vector<int> type;
	if (this->MaxResultsNum < 1) {
		getcontoursobject.GetContoursByRuns(ImageThreshcut, ContoursOri, this->ContoursboundingOri, areastemp, type, this->HierarchyOri, SonIndexsOri, this->maskrect.x, this->maskrect.y,MAXINT);   //,SonIndexsOri
	}
	else {
		getcontoursobject.GetContoursByRuns(ImageThreshcut, ContoursOri, this->ContoursboundingOri, areastemp, type, this->HierarchyOri, SonIndexsOri, this->maskrect.x, this->maskrect.y, this->MaxResultsNum);   //,SonIndexsOri

	}



	time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
	start_ = static_cast<double>(cv::getTickCount());




	//
	//map<int, int> indexmap;
	ConnectivityLabels.clear();
	vector<vector<int>> SonIndexsOri__;
	vector<int> indexmap;
	areaforcontours.clear();
	//
	for (int i = 0; i < this->ContoursOri.size(); i++) {
		indexmap.push_back(-1);
		if (areastemp[i] >= this->AreaMin) {
			indexmap[i] = this->Hierarchy_1.size();
			this->Contours.push_back(ContoursOri[i]);
			this->ConnectivityLabels.push_back(type[i]);     //连通域特性这里已经得到了
			this->Hierarchy_1.push_back(HierarchyOri[i]);      //父轮廓索引HierarchyOri[i][1]
			//
			this->Contoursbounding.push_back(this->ContoursboundingOri[i]);
			//
			SonIndexsOri__.push_back(SonIndexsOri[i]);
			//
			areaforcontours.push_back(areastemp[i]);
		}
	}



	time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
	start_ = static_cast<double>(cv::getTickCount());




	//测试代码，计算轮廓所表示的轮廓
	ContourRuns.clear();
	ContourRuns.resize(this->Contoursbounding.size());
	//
	ccInsPoint runstart, runend;
	int flag = 0;
	//
	for (int i = 0; i < this->Contoursbounding.size(); i++) {
		vector<ccInsPoint> points;
		points .assign(this->Contoursbounding[i].contour, this->Contoursbounding[i].contour+ this->Contoursbounding[i].contourlength);
		std::sort(points.begin(), points.end(), [](const ccInsPoint& a, const ccInsPoint& b) {
			return (a.Y == b.Y) ? (a.X < b.X) : (a.Y < b.Y);
		});
		//
		flag = 0;
		int j;
		for (j = 0; j < points.size();) {
			if (flag==0 && j%2==0) {
				runstart = points[j];
				flag = 1;
				j++;
				continue;
			}
			else {
				runend = points[j];
				if (runend.X != points[j+1].X || runend.Y != points[j + 1].Y) {
					this->ContourRuns[i].push_back(Run(runstart.X, runend.X, runstart.Y));
					flag = 0;
					j++;
					continue;
				}
				else {
					j+=2;
					continue;
				}
			}
		}
	}


	time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
	start_ = static_cast<double>(cv::getTickCount());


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


	time4_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
	start_ = static_cast<double>(cv::getTickCount());
	return true;
}






bool InsBlobConnectionVPro::run_mask(cv::Mat& ImageInput) {
	double start = static_cast<double>(cv::getTickCount());
	//
	double start1 = static_cast<double>(cv::getTickCount());

	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return false;
	}
	//【在调用run函数前如有需要，提前绘制mask图像】
	//【1】第一步：图像二值化:0.固定单阈值分割    1.固定双阈值分割   2.局部阈值分割   3.相对阈值分割    4.自动阈值分割（otsu）
	if (this->ThresholdType == 0) {
		//固定单阈值分割
		this->ThresholdHardAbs_Single(ImageInput);
	}
	else if (this->ThresholdType == 1) {
		//固定双阈值分割
		this->ThresholdHardAbs_Double(ImageInput);
	}
	else if (this->ThresholdType == 2) {
		//局部阈值分割
		this->DynThreshold(ImageInput);
	}
	else if (this->ThresholdType == 3) {
		//相对阈值分割
		this->ThresholdHardRela(ImageInput);
	}
	else if (this->ThresholdType == 4) {
		//自动阈值分割
		this->ThresholdHardAuto(ImageInput);
	}
	else {
		//缺省：固定单阈值分割
		this->ThresholdHardAbs_Single(ImageInput);
	}




	//【2】第二步：形态学处理
	//0：erode水平、1：erode竖直 、2：erode方形
	//3：dilate水平 、4：dilate竖直 、5：dilate方形
	//6：close水平 、7：close竖直 、8：close方形
	//9：opencv水平 、10：opencv竖直 、11：opencv方形
	cv::Mat ImageThreshCut = ImageThresh;
	for (int i = 0; i < this->morphologylist.size(); i++) {
		if (morphologylist[i] == 0) {
			ErodeHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 1) {
			ErodeVert(ImageThreshCut);
		}
		else if (morphologylist[i] == 2) {
			ErodeSquare(ImageThreshCut);
		}
		else if (morphologylist[i] == 3) {
			DilateHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 4) {
			DilateVert(ImageThreshCut);
		}
		else if (morphologylist[i] == 5) {
			DilateSquare(ImageThreshCut);
		}

		else if (morphologylist[i] == 6) {
			CloseHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 7) {
			CloseVert(ImageThreshCut);
		}
		else if (morphologylist[i] == 8) {
			CloseSquare(ImageThreshCut);
		}
		else if (morphologylist[i] == 9) {
			OpenHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 10) {
			OpenVert(ImageThreshCut);
		}
		else {
			OpenSquare(ImageThreshCut);
		}
	}


	time1 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//【3】第三步：连通域提取
	GetContours(ImageThreshCut);

	time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());




	//【5】第五步：初始化特征列表
	int Contourssize = this->Contours.size();
	//
	this->Areas.clear();
	this->Perimeters.clear();
	this->NumChildrens.clear();
	this->CenterMassXs.clear();
	this->CenterMassYs.clear();
	this->InertiaXs.clear();
	this->InertiaYs.clear();
	this->InertiaMins.clear();
	this->InertiaMaxs.clear();
	this->Elongations.clear();
	this->Angles.clear();
	this->ACircularitys.clear();
	this->ACircularityRMSs.clear();
	this->ImageBoundCenterXs.clear();
	this->ImageBoundCenterYs.clear();
	this->ImageBoundMinXs.clear();
	this->ImageBoundMaxXs.clear();
	this->ImageBoundMinYs.clear();
	this->ImageBoundMaxYs.clear();
	this->ImageBoundWidths.clear();
	this->ImageBoundHeights.clear();
	this->ImageBoundAspects.clear();
	this->BoundCenterXs.clear();
	this->BoundCenterYs.clear();
	this->BoundWidths.clear();
	this->BoundHeights.clear();
	this->BoundAspects.clear();
	//
	this->PrincipalBoundCenterXs.clear();
	this->PrincipalBoundCenterYs.clear();
	this->PrincipalBoundWidths.clear();
	this->PrincipalBoundHeights.clear();
	this->PrincipalBoundAspects.clear();
	//
	this->MinAreaBoundCenterXs.clear();
	this->MinAreaBoundCenterYs.clear();
	this->MinAreaBoundWidths.clear();
	this->MinAreaBoundHeights.clear();
	this->MinAreaBoundAspects.clear();
	//
	this->ImageBoundingBoxes.clear();
	this->MinAreaBoundingBoxes.clear();
	this->PrincipalBoundingBoxes.clear();
	this->BoundingBoxes.clear();
	//
	//this->Centers.clear();
	//
	this->IfSelectedContours = vector<int>(Contourssize, 1);
	this->ContoursSelectindex.clear();
	for (int i = 0; i < Contourssize; i++) {
		//[1]轮廓在筛选算法中的选中情况
		this->ContoursSelectindex.push_back(i);
	}
	//
	this->SortContourIndexs = this->ContoursSelectindex;






	//【6】计算面积和质心
	this->CountArea();
	this->CountCenter();






	//【7】计算属性及筛选
	if (flagFeatures.size() != 38 || flagCountFeatures.size() != 38 || selectFeaturesLow.size() != 38 || selectFeaturesHigh.size() != 38) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return false;
	}
	if (flagFeatures[0] !=0) {
		this->SelectShape(Features_BlobVPro::Area, selectFeaturesLow[0], selectFeaturesHigh[0], flagFeatures[0] == 1);
	}
	else {
		if (flagCountFeatures[0] == 1) {
			this->CountShape(Features_BlobVPro::Area);
		}
	}
	if (flagFeatures[1] != 0) {
		this->SelectShape(Features_BlobVPro::Perimeter, selectFeaturesLow[1], selectFeaturesHigh[1], flagFeatures[1] == 1);
	}
	else {
		if (flagCountFeatures[1] == 1) {
			this->CountShape(Features_BlobVPro::Perimeter);
		}
	}
	if (flagFeatures[2] != 0) {
		this->SelectShape(Features_BlobVPro::NumChildren, selectFeaturesLow[2], selectFeaturesHigh[2], flagFeatures[2] == 1);
	}
	else {
		if (flagCountFeatures[2] == 1) {
			this->CountShape(Features_BlobVPro::NumChildren);
		}
	}
	if (flagFeatures[3] != 0) {
		this->SelectShape(Features_BlobVPro::CenterMassX, selectFeaturesLow[3], selectFeaturesHigh[3], flagFeatures[3] == 1);
	}
	else {
		if (flagCountFeatures[3] == 1) {
			this->CountShape(Features_BlobVPro::CenterMassX);
		}
	}
	if (flagFeatures[4] != 0) {
		this->SelectShape(Features_BlobVPro::CenterMassY, selectFeaturesLow[4], selectFeaturesHigh[4], flagFeatures[4] == 1);
	}
	else {
		if (flagCountFeatures[4] == 1) {
			this->CountShape(Features_BlobVPro::CenterMassY);
		}
	}
	if (flagFeatures[5] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaX, selectFeaturesLow[5], selectFeaturesHigh[5], flagFeatures[5] == 1);
	}
	else {
		if (flagCountFeatures[5] == 1) {
			this->CountShape(Features_BlobVPro::InertiaX);
		}
	}
	if (flagFeatures[6] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaY, selectFeaturesLow[6], selectFeaturesHigh[6], flagFeatures[6] == 1);
	}
	else {
		if (flagCountFeatures[6] == 1) {
			this->CountShape(Features_BlobVPro::InertiaY);
		}
	}
	if (flagFeatures[7] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaMin, selectFeaturesLow[7], selectFeaturesHigh[7], flagFeatures[7] == 1);
	}
	else {
		if (flagCountFeatures[7] == 1) {
			this->CountShape(Features_BlobVPro::InertiaMin);
		}
	}
	if (flagFeatures[8] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaMax, selectFeaturesLow[8], selectFeaturesHigh[8], flagFeatures[8] == 1);
	}
	else {
		if (flagCountFeatures[8] == 1) {
			this->CountShape(Features_BlobVPro::InertiaMax);
		}
	}
	if (flagFeatures[9] != 0) {
		this->SelectShape(Features_BlobVPro::Elongation, selectFeaturesLow[9], selectFeaturesHigh[9], flagFeatures[9] == 1);
	}
	else {
		if (flagCountFeatures[9] == 1) {
			this->CountShape(Features_BlobVPro::Elongation);
		}
	}
	if (flagFeatures[10] != 0) {
		this->SelectShape(Features_BlobVPro::Angle, selectFeaturesLow[10], selectFeaturesHigh[10], flagFeatures[10] == 1);
	}
	else {
		if (flagCountFeatures[10] == 1) {
			this->CountShape(Features_BlobVPro::Angle);
		}
	}
	if (flagFeatures[11] != 0) {
		this->SelectShape(Features_BlobVPro::ACircularity, selectFeaturesLow[11], selectFeaturesHigh[11], flagFeatures[11] == 1);
	}
	else {
		if (flagCountFeatures[11] == 1) {
			this->CountShape(Features_BlobVPro::ACircularity);
		}
	}
	if (flagFeatures[12] != 0) {
		this->SelectShape(Features_BlobVPro::ACircularityRMS, selectFeaturesLow[12], selectFeaturesHigh[12], flagFeatures[12] == 1);
	}
	else {
		if (flagCountFeatures[12] == 1) {
			this->CountShape(Features_BlobVPro::ACircularityRMS);
		}
	}
	if (flagFeatures[13] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundCenterX, selectFeaturesLow[13], selectFeaturesHigh[13], flagFeatures[13] == 1);
	}
	else {
		if (flagCountFeatures[13] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundCenterX);
		}
	}
	if (flagFeatures[14] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundCenterY, selectFeaturesLow[14], selectFeaturesHigh[14], flagFeatures[14] == 1);
	}
	else {
		if (flagCountFeatures[14] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundCenterY);
		}
	}
	if (flagFeatures[15] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMinX, selectFeaturesLow[15], selectFeaturesHigh[15], flagFeatures[15] == 1);
	}
	else {
		if (flagCountFeatures[15] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMinX);
		}
	}
	if (flagFeatures[16] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMaxX, selectFeaturesLow[16], selectFeaturesHigh[16], flagFeatures[16] == 1);
	}
	else {
		if (flagCountFeatures[16] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMaxX);
		}
	}
	if (flagFeatures[17] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMinY, selectFeaturesLow[17], selectFeaturesHigh[17], flagFeatures[17] == 1);
	}
	else {
		if (flagCountFeatures[17] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMinY);
		}
	}
	if (flagFeatures[18] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMaxY, selectFeaturesLow[18], selectFeaturesHigh[18], flagFeatures[18] == 1);
	}
	else {
		if (flagCountFeatures[18] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMaxY);
		}
	}
	if (flagFeatures[19] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundWidth, selectFeaturesLow[19], selectFeaturesHigh[19], flagFeatures[19] == 1);
	}
	else {
		if (flagCountFeatures[19] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundWidth);
		}
	}
	if (flagFeatures[20] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundHeight, selectFeaturesLow[20], selectFeaturesHigh[20], flagFeatures[20] == 1);
	}
	else {
		if (flagCountFeatures[20] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundHeight);
		}
	}
	if (flagFeatures[21] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundAspect, selectFeaturesLow[21], selectFeaturesHigh[21], flagFeatures[21] == 1);
	}
	else {
		if (flagCountFeatures[21] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundAspect);
		}
	}
	if (flagFeatures[22] != 0) {
		this->SelectShape(Features_BlobVPro::BoundCenterX, selectFeaturesLow[22], selectFeaturesHigh[22], flagFeatures[22] == 1);
	}
	else {
		if (flagCountFeatures[22] == 1) {
			this->CountShape(Features_BlobVPro::BoundCenterX);
		}
	}
	if (flagFeatures[23] != 0) {
		this->SelectShape(Features_BlobVPro::BoundCenterY, selectFeaturesLow[23], selectFeaturesHigh[23], flagFeatures[23] == 1);
	}
	else {
		if (flagCountFeatures[23] == 1) {
			this->CountShape(Features_BlobVPro::BoundCenterY);
		}
	}
	if (flagFeatures[24] != 0) {
		this->SelectShape(Features_BlobVPro::BoundWidth, selectFeaturesLow[24], selectFeaturesHigh[24], flagFeatures[24] == 1);
	}
	else {
		if (flagCountFeatures[24] == 1) {
			this->CountShape(Features_BlobVPro::BoundWidth);
		}
	}
	if (flagFeatures[25] != 0) {
		this->SelectShape(Features_BlobVPro::BoundHeight, selectFeaturesLow[25], selectFeaturesHigh[25], flagFeatures[25] == 1);
	}
	else {
		if (flagCountFeatures[25] == 1) {
			this->CountShape(Features_BlobVPro::BoundHeight);
		}
	}
	if (flagFeatures[26] != 0) {
		this->SelectShape(Features_BlobVPro::BoundAspect, selectFeaturesLow[26], selectFeaturesHigh[26], flagFeatures[26] == 1);
	}
	else {
		if (flagCountFeatures[26] == 1) {
			this->CountShape(Features_BlobVPro::BoundAspect);
		}
	}	//新增
	if (flagFeatures[27] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundCenterX, selectFeaturesLow[27], selectFeaturesHigh[27], flagFeatures[27] == 1);
	}
	else {
		if (flagCountFeatures[27] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundCenterX);
		}
	}
	if (flagFeatures[28] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundCenterY, selectFeaturesLow[28], selectFeaturesHigh[28], flagFeatures[28] == 1);
	}
	else {
		if (flagCountFeatures[28] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundCenterY);
		}
	}
	if (flagFeatures[29] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundWidth, selectFeaturesLow[29], selectFeaturesHigh[29], flagFeatures[29] == 1);
	}
	else {
		if (flagCountFeatures[29] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundWidth);
		}
	}
	if (flagFeatures[30] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundHeight, selectFeaturesLow[30], selectFeaturesHigh[30], flagFeatures[30] == 1);
	}
	else {
		if (flagCountFeatures[30] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundHeight);
		}
	}
	if (flagFeatures[31] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundAspect, selectFeaturesLow[31], selectFeaturesHigh[31], flagFeatures[31] == 1);
	}
	else {
		if (flagCountFeatures[31] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundAspect);
		}
	}
	if (flagFeatures[32] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundCenterX, selectFeaturesLow[32], selectFeaturesHigh[32], flagFeatures[32] == 1);
	}
	else {
		if (flagCountFeatures[32] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundCenterX);
		}
	}
	if (flagFeatures[33] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundCenterY, selectFeaturesLow[33], selectFeaturesHigh[33], flagFeatures[33] == 1);
	}
	else {
		if (flagCountFeatures[33] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundCenterY);
		}
	}
	if (flagFeatures[34] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundWidth, selectFeaturesLow[34], selectFeaturesHigh[34], flagFeatures[34] == 1);
	}
	else {
		if (flagCountFeatures[34] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundWidth);
		}
	}
	if (flagFeatures[35] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundHeight, selectFeaturesLow[35], selectFeaturesHigh[35], flagFeatures[35] == 1);
	}
	else {
		if (flagCountFeatures[35] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundHeight);
		}
	}
	if (flagFeatures[36] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundAspect, selectFeaturesLow[36], selectFeaturesHigh[36], flagFeatures[36]==1);
	}
	else {
		if (flagCountFeatures[36] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundAspect);
		}
	}
	if (flagFeatures[37] != 0) {
		this->SelectShape(Features_BlobVPro::ConnectivityLabel, selectFeaturesLow[37], selectFeaturesHigh[37], flagFeatures[36] == 1);
	}
	else {
		if (flagCountFeatures[37] == 1) {
			this->CountShape(Features_BlobVPro::ConnectivityLabel);
		}
	}




	time4 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//
	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return true;
}



bool InsBlobConnectionVPro::run_nomask(cv::Mat& ImageInput) {
	double start = static_cast<double>(cv::getTickCount());
	//
	double start1 = static_cast<double>(cv::getTickCount());

	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return false;
	}



	//【在调用run函数前如有需要，提前绘制mask图像】
	//【1】第一步：图像二值化
	//0.固定单阈值分割    1.固定双阈值分割   2.局部阈值分割   3.相对阈值分割    4.自动阈值分割（otsu）
	if (this->ThresholdType == 0) {
		//固定单阈值分割
		this->ThresholdHardAbs_Single_nomask(ImageInput);
	}
	else if (this->ThresholdType == 1) {
		//固定双阈值分割
		this->ThresholdHardAbs_Double_nomask(ImageInput);
	}
	else if (this->ThresholdType == 2) {
		//局部阈值分割
		this->DynThreshold_nomask(ImageInput);
	}
	else if (this->ThresholdType == 3) {
		//相对阈值分割
		this->ThresholdHardRela_nomask(ImageInput);
	}
	else if (this->ThresholdType == 4) {
		//自动阈值分割
		this->ThresholdHardAuto_nomask(ImageInput);
	}
	else {
		//缺省：固定单阈值分割
		this->ThresholdHardAbs_Single_nomask(ImageInput);
	}





	//【2】第二步：形态学处理
	//0：erode水平、1：erode竖直 、2：erode方形
	//3：dilate水平 、4：dilate竖直 、5：dilate方形
	//6：close水平 、7：close竖直 、8：close方形
	//9：opencv水平 、10：opencv竖直 、11：opencv方形
	cv::Mat ImageThreshCut = ImageThresh;
	for (int i = 0; i < this->morphologylist.size(); i++) {
		if (morphologylist[i] == 0) {
			ErodeHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 1) {
			ErodeVert(ImageThreshCut);
		}
		else if (morphologylist[i] == 2) {
			ErodeSquare(ImageThreshCut);
		}
		else if (morphologylist[i] == 3) {
			DilateHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 4) {
			DilateVert(ImageThreshCut);
		}
		else if (morphologylist[i] == 5) {
			DilateSquare(ImageThreshCut);
		}

		else if (morphologylist[i] == 6) {
			CloseHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 7) {
			CloseVert(ImageThreshCut);
		}
		else if (morphologylist[i] == 8) {
			CloseSquare(ImageThreshCut);
		}
		else if (morphologylist[i] == 9) {
			OpenHori(ImageThreshCut);
		}
		else if (morphologylist[i] == 10) {
			OpenVert(ImageThreshCut);
		}
		else {
			OpenSquare(ImageThreshCut);
		}
	}

	time1 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//【3】第三步：连通域提取
	GetContours(ImageThreshCut);

	time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());




	//【5】第五步：初始化特征列表
	int Contourssize = this->Contours.size();
	//
	this->Areas.clear();
	this->Perimeters.clear();
	this->NumChildrens.clear();
	this->CenterMassXs.clear();
	this->CenterMassYs.clear();
	this->InertiaXs.clear();
	this->InertiaYs.clear();
	this->InertiaMins.clear();
	this->InertiaMaxs.clear();
	this->Elongations.clear();
	this->Angles.clear();
	this->ACircularitys.clear();
	this->ACircularityRMSs.clear();
	this->ImageBoundCenterXs.clear();
	this->ImageBoundCenterYs.clear();
	this->ImageBoundMinXs.clear();
	this->ImageBoundMaxXs.clear();
	this->ImageBoundMinYs.clear();
	this->ImageBoundMaxYs.clear();
	this->ImageBoundWidths.clear();
	this->ImageBoundHeights.clear();
	this->ImageBoundAspects.clear();
	this->BoundCenterXs.clear();
	this->BoundCenterYs.clear();
	this->BoundWidths.clear();
	this->BoundHeights.clear();
	this->BoundAspects.clear();
	//
	this->PrincipalBoundCenterXs.clear();
	this->PrincipalBoundCenterYs.clear();
	this->PrincipalBoundWidths.clear();
	this->PrincipalBoundHeights.clear();
	this->PrincipalBoundAspects.clear();
	//
	this->MinAreaBoundCenterXs.clear();
	this->MinAreaBoundCenterYs.clear();
	this->MinAreaBoundWidths.clear();
	this->MinAreaBoundHeights.clear();
	this->MinAreaBoundAspects.clear();
	//
	this->ImageBoundingBoxes.clear();
	this->MinAreaBoundingBoxes.clear();
	this->PrincipalBoundingBoxes.clear();
	this->BoundingBoxes.clear();
	//
	//this->Centers.clear();
	//
	this->IfSelectedContours = vector<int>(Contourssize, 1);
	this->ContoursSelectindex.clear();
	for (int i = 0; i < Contourssize; i++) {
		//[1]轮廓在筛选算法中的选中情况
		this->ContoursSelectindex.push_back(i);
	}
	//
	this->SortContourIndexs = this->ContoursSelectindex;






	//【6】计算面积和质心
	this->CountArea();
	this->CountCenter();






	//【7】计算属性及筛选
	if (flagFeatures.size() != 38 || flagCountFeatures.size() != 38 || selectFeaturesLow.size() != 38|| selectFeaturesHigh.size() != 38) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return false;
	}
	if (flagFeatures[0] != 0) {
		this->SelectShape(Features_BlobVPro::Area, selectFeaturesLow[0], selectFeaturesHigh[0], flagFeatures[0] == 1);
	}
	else {
		if (flagCountFeatures[0] == 1) {
			this->CountShape(Features_BlobVPro::Area);
		}
	}
	if (flagFeatures[1] != 0) {
		this->SelectShape(Features_BlobVPro::Perimeter, selectFeaturesLow[1], selectFeaturesHigh[1], flagFeatures[1] == 1);
	}
	else {
		if (flagCountFeatures[1] == 1) {
			this->CountShape(Features_BlobVPro::Perimeter);
		}
	}
	if (flagFeatures[2] != 0) {
		this->SelectShape(Features_BlobVPro::NumChildren, selectFeaturesLow[2], selectFeaturesHigh[2], flagFeatures[2] == 1);
	}
	else {
		if (flagCountFeatures[2] == 1) {
			this->CountShape(Features_BlobVPro::NumChildren);
		}
	}
	if (flagFeatures[3] != 0) {
		this->SelectShape(Features_BlobVPro::CenterMassX, selectFeaturesLow[3], selectFeaturesHigh[3], flagFeatures[3] == 1);
	}
	else {
		if (flagCountFeatures[3] == 1) {
			this->CountShape(Features_BlobVPro::CenterMassX);
		}
	}
	if (flagFeatures[4] != 0) {
		this->SelectShape(Features_BlobVPro::CenterMassY, selectFeaturesLow[4], selectFeaturesHigh[4], flagFeatures[4] == 1);
	}
	else {
		if (flagCountFeatures[4] == 1) {
			this->CountShape(Features_BlobVPro::CenterMassY);
		}
	}
	if (flagFeatures[5] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaX, selectFeaturesLow[5], selectFeaturesHigh[5], flagFeatures[5] == 1);
	}
	else {
		if (flagCountFeatures[5] == 1) {
			this->CountShape(Features_BlobVPro::InertiaX);
		}
	}
	if (flagFeatures[6] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaY, selectFeaturesLow[6], selectFeaturesHigh[6], flagFeatures[6] == 1);
	}
	else {
		if (flagCountFeatures[6] == 1) {
			this->CountShape(Features_BlobVPro::InertiaY);
		}
	}
	if (flagFeatures[7] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaMin, selectFeaturesLow[7], selectFeaturesHigh[7], flagFeatures[7] == 1);
	}
	else {
		if (flagCountFeatures[7] == 1) {
			this->CountShape(Features_BlobVPro::InertiaMin);
		}
	}
	if (flagFeatures[8] != 0) {
		this->SelectShape(Features_BlobVPro::InertiaMax, selectFeaturesLow[8], selectFeaturesHigh[8], flagFeatures[8] == 1);
	}
	else {
		if (flagCountFeatures[8] == 1) {
			this->CountShape(Features_BlobVPro::InertiaMax);
		}
	}
	if (flagFeatures[9] != 0) {
		this->SelectShape(Features_BlobVPro::Elongation, selectFeaturesLow[9], selectFeaturesHigh[9], flagFeatures[9] == 1);
	}
	else {
		if (flagCountFeatures[9] == 1) {
			this->CountShape(Features_BlobVPro::Elongation);
		}
	}
	if (flagFeatures[10] != 0) {
		this->SelectShape(Features_BlobVPro::Angle, selectFeaturesLow[10], selectFeaturesHigh[10], flagFeatures[10] == 1);
	}
	else {
		if (flagCountFeatures[10] == 1) {
			this->CountShape(Features_BlobVPro::Angle);
		}
	}
	if (flagFeatures[11] != 0) {
		this->SelectShape(Features_BlobVPro::ACircularity, selectFeaturesLow[11], selectFeaturesHigh[11], flagFeatures[11] == 1);
	}
	else {
		if (flagCountFeatures[11] == 1) {
			this->CountShape(Features_BlobVPro::ACircularity);
		}
	}
	if (flagFeatures[12] != 0) {
		this->SelectShape(Features_BlobVPro::ACircularityRMS, selectFeaturesLow[12], selectFeaturesHigh[12], flagFeatures[12] == 1);
	}
	else {
		if (flagCountFeatures[12] == 1) {
			this->CountShape(Features_BlobVPro::ACircularityRMS);
		}
	}
	if (flagFeatures[13] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundCenterX, selectFeaturesLow[13], selectFeaturesHigh[13], flagFeatures[13] == 1);
	}
	else {
		if (flagCountFeatures[13] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundCenterX);
		}
	}
	if (flagFeatures[14] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundCenterY, selectFeaturesLow[14], selectFeaturesHigh[14], flagFeatures[14] == 1);
	}
	else {
		if (flagCountFeatures[14] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundCenterY);
		}
	}
	if (flagFeatures[15] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMinX, selectFeaturesLow[15], selectFeaturesHigh[15], flagFeatures[15] == 1);
	}
	else {
		if (flagCountFeatures[15] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMinX);
		}
	}
	if (flagFeatures[16] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMaxX, selectFeaturesLow[16], selectFeaturesHigh[16], flagFeatures[16] == 1);
	}
	else {
		if (flagCountFeatures[16] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMaxX);
		}
	}
	if (flagFeatures[17] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMinY, selectFeaturesLow[17], selectFeaturesHigh[17], flagFeatures[17] == 1);
	}
	else {
		if (flagCountFeatures[17] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMinY);
		}
	}
	if (flagFeatures[18] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundMaxY, selectFeaturesLow[18], selectFeaturesHigh[18], flagFeatures[18] == 1);
	}
	else {
		if (flagCountFeatures[18] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundMaxY);
		}
	}
	if (flagFeatures[19] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundWidth, selectFeaturesLow[19], selectFeaturesHigh[19], flagFeatures[19] == 1);
	}
	else {
		if (flagCountFeatures[19] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundWidth);
		}
	}
	if (flagFeatures[20] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundHeight, selectFeaturesLow[20], selectFeaturesHigh[20], flagFeatures[20] == 1);
	}
	else {
		if (flagCountFeatures[20] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundHeight);
		}
	}
	if (flagFeatures[21] != 0) {
		this->SelectShape(Features_BlobVPro::ImageBoundAspect, selectFeaturesLow[21], selectFeaturesHigh[21], flagFeatures[21] == 1);
	}
	else {
		if (flagCountFeatures[21] == 1) {
			this->CountShape(Features_BlobVPro::ImageBoundAspect);
		}
	}
	if (flagFeatures[22] != 0) {
		this->SelectShape(Features_BlobVPro::BoundCenterX, selectFeaturesLow[22], selectFeaturesHigh[22], flagFeatures[22] == 1);
	}
	else {
		if (flagCountFeatures[22] == 1) {
			this->CountShape(Features_BlobVPro::BoundCenterX);
		}
	}
	if (flagFeatures[23] != 0) {
		this->SelectShape(Features_BlobVPro::BoundCenterY, selectFeaturesLow[23], selectFeaturesHigh[23], flagFeatures[23] == 1);
	}
	else {
		if (flagCountFeatures[23] == 1) {
			this->CountShape(Features_BlobVPro::BoundCenterY);
		}
	}
	if (flagFeatures[24] != 0) {
		this->SelectShape(Features_BlobVPro::BoundWidth, selectFeaturesLow[24], selectFeaturesHigh[24], flagFeatures[24] == 1);
	}
	else {
		if (flagCountFeatures[24] == 1) {
			this->CountShape(Features_BlobVPro::BoundWidth);
		}
	}
	if (flagFeatures[25] != 0) {
		this->SelectShape(Features_BlobVPro::BoundHeight, selectFeaturesLow[25], selectFeaturesHigh[25], flagFeatures[25] == 1);
	}
	else {
		if (flagCountFeatures[25] == 1) {
			this->CountShape(Features_BlobVPro::BoundHeight);
		}
	}
	if (flagFeatures[26] != 0) {
		this->SelectShape(Features_BlobVPro::BoundAspect, selectFeaturesLow[26], selectFeaturesHigh[26], flagFeatures[26] == 1);
	}
	else {
		if (flagCountFeatures[26] == 1) {
			this->CountShape(Features_BlobVPro::BoundAspect);
		}
	}	//新增
	if (flagFeatures[27] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundCenterX, selectFeaturesLow[27], selectFeaturesHigh[27], flagFeatures[27] == 1);
	}
	else {
		if (flagCountFeatures[27] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundCenterX);
		}
	}
	if (flagFeatures[28] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundCenterY, selectFeaturesLow[28], selectFeaturesHigh[28], flagFeatures[28] == 1);
	}
	else {
		if (flagCountFeatures[28] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundCenterY);
		}
	}
	if (flagFeatures[29] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundWidth, selectFeaturesLow[29], selectFeaturesHigh[29], flagFeatures[29] == 1);
	}
	else {
		if (flagCountFeatures[29] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundWidth);
		}
	}
	if (flagFeatures[30] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundHeight, selectFeaturesLow[30], selectFeaturesHigh[30], flagFeatures[30] == 1);
	}
	else {
		if (flagCountFeatures[30] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundHeight);
		}
	}
	if (flagFeatures[31] != 0) {
		this->SelectShape(Features_BlobVPro::PrincipalBoundAspect, selectFeaturesLow[31], selectFeaturesHigh[31], flagFeatures[31] == 1);
	}
	else {
		if (flagCountFeatures[31] == 1) {
			this->CountShape(Features_BlobVPro::PrincipalBoundAspect);
		}
	}
	if (flagFeatures[32] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundCenterX, selectFeaturesLow[32], selectFeaturesHigh[32], flagFeatures[32] == 1);
	}
	else {
		if (flagCountFeatures[32] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundCenterX);
		}
	}
	if (flagFeatures[33] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundCenterY, selectFeaturesLow[33], selectFeaturesHigh[33], flagFeatures[33] == 1);
	}
	else {
		if (flagCountFeatures[33] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundCenterY);
		}
	}
	if (flagFeatures[34] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundWidth, selectFeaturesLow[34], selectFeaturesHigh[34], flagFeatures[34] == 1);
	}
	else {
		if (flagCountFeatures[34] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundWidth);
		}
	}
	if (flagFeatures[35] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundHeight, selectFeaturesLow[35], selectFeaturesHigh[35], flagFeatures[35] == 1);
	}
	else {
		if (flagCountFeatures[35] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundHeight);
		}
	}
	if (flagFeatures[36] != 0) {
		this->SelectShape(Features_BlobVPro::MinAreaBoundAspect, selectFeaturesLow[36], selectFeaturesHigh[36], flagFeatures[36] == 1);
	}
	else {
		if (flagCountFeatures[36] == 1) {
			this->CountShape(Features_BlobVPro::MinAreaBoundAspect);
		}
	}
	if (flagFeatures[37] != 0) {
		this->SelectShape(Features_BlobVPro::ConnectivityLabel, selectFeaturesLow[37], selectFeaturesHigh[37], flagFeatures[37] == 1);
	}
	else {
		if (flagCountFeatures[37] == 1) {
			this->CountShape(Features_BlobVPro::ConnectivityLabel);
		}
	}




	time4 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//
	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return true;
}








double InsBlobConnectionVPro::getProcessingTime() {
	return this->ProcessingTime;
}
