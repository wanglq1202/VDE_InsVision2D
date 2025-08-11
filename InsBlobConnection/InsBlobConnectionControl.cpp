#include"pch.h"
#include"InsBlobConnection.h"



InsBlobConnection::InsBlobConnection() {
	this->ProcessingTime = 0;
	//
	this->InputDepth = 0;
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
	this->IfCountContours = 1;
	//
	threshlow_8 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_8 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	threshlow_16 = _mm_set_epi16(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_16 = _mm_set_epi16(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	this->angleBoundingbox = 0.0;
}


InsBlobConnection::InsBlobConnection(ParamNamesBlob params) {
	this->ProcessingTime = 0;
	//
	this->InputDepth = params.InputDepth_Blob;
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
	this->IfCountContours = params.IfCountContours_Blob;
	//
	threshlow_8 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_8 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	threshlow_16 = _mm_set_epi16(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_16 = _mm_set_epi16(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	this->angleBoundingbox = params.AngleBoundingbox_Blob;
}



void InsBlobConnection::SetParameters(ParamNamesBlob params) {
	double start, time;
	start = static_cast<double>(cv::getTickCount());
	//
	this->InputDepth = params.InputDepth_Blob;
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
	this->IfCountContours = params.IfCountContours_Blob;
	//
	threshlow_8 = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_8 = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	threshlow_16 = _mm_set_epi16(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_16 = _mm_set_epi16(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
	//
	this->angleBoundingbox = params.AngleBoundingbox_Blob;
	return;
}



bool InsBlobConnection::run_mask(cv::Mat& ImageInput) {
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
	this->connections.clear();
	if (this->MaxResultsNum > 0) {
		GetConnections_FromBinaryImage(ImageThreshCut, this->connections, this->maskrect.x, this->maskrect.y, this->MaxResultsNum);
	}
	else {
		GetConnections_FromBinaryImage(ImageThreshCut, this->connections, this->maskrect.x, this->maskrect.y);
	}

	//
	////【实现1】
	//this->connectionsMinAreaConfine.clear();
	//int connectionscount = this->connections.size();
	//for (int i = 0; i < connectionscount; i++) {
	//	if (this->connections[i].area >= AreaMin) {
	//		this->connectionsMinAreaConfine.push_back(this->connections[i]);
	//	}
	//}


	//【实现2】
	int connectionscount = this->connections.size();
	this->connectionsMinAreaConfine.resize(connectionscount);
	int indextemp = 0;
	for (int i = 0; i < connectionscount; i++) {
		if (this->connections[i].area >= AreaMin) {
			this->connectionsMinAreaConfine[indextemp++] = this->connections[i];
		}
	}
	this->connectionsMinAreaConfine.erase(this->connectionsMinAreaConfine.begin() + indextemp, this->connectionsMinAreaConfine.end());




	time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	////////zhangyuantest
	//this->connectionsMinAreaConfine.clear();



	//【4】第四步：内外轮廓提取
	if (this->IfCountContours != 0) {
		//getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		getcontoursobject.GetContoursByRegions_Subpixel(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);

	}
	else {
		contoursofregion ct;
		ct.contoursinsidenum = 0;
		ct.contouroutside.contourlength = 0;
		this->contoursMinAreaConfine = vector<contoursofregion>(this->connectionsMinAreaConfine.size(), ct);
	}






	time3 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());



	//【5】第五步：初始化特征列表
	int Contourssize = this->contoursMinAreaConfine.size();
	//
	this->Areas.clear();
	this->Perimeters.clear();
	this->NumHoles.clear();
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
	this->ContoursSelect = this->contoursMinAreaConfine;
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
	if (flagFeatures.size() != 37 || flagCountFeatures.size() != 37 || selectFeaturesLow.size() != 37 || selectFeaturesHigh.size() != 37) {
		this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
		return false;
	}
	if (flagFeatures[0] !=0) {
		this->SelectShape(Features_Blob::Area, selectFeaturesLow[0], selectFeaturesHigh[0], flagFeatures[0] == 1);
	}
	else {
		if (flagCountFeatures[0] == 1) {
			this->CountShape(Features_Blob::Area);
		}
	}
	if (flagFeatures[1] != 0) {
		this->SelectShape(Features_Blob::Perimeter, selectFeaturesLow[1], selectFeaturesHigh[1], flagFeatures[1] == 1);
	}
	else {
		if (flagCountFeatures[1] == 1) {
			this->CountShape(Features_Blob::Perimeter);
		}
	}
	if (flagFeatures[2] != 0) {
		this->SelectShape(Features_Blob::NumHoles, selectFeaturesLow[2], selectFeaturesHigh[2], flagFeatures[2] == 1);
	}
	else {
		if (flagCountFeatures[2] == 1) {
			this->CountShape(Features_Blob::NumHoles);
		}
	}
	if (flagFeatures[3] != 0) {
		this->SelectShape(Features_Blob::CenterMassX, selectFeaturesLow[3], selectFeaturesHigh[3], flagFeatures[3] == 1);
	}
	else {
		if (flagCountFeatures[3] == 1) {
			this->CountShape(Features_Blob::CenterMassX);
		}
	}
	if (flagFeatures[4] != 0) {
		this->SelectShape(Features_Blob::CenterMassY, selectFeaturesLow[4], selectFeaturesHigh[4], flagFeatures[4] == 1);
	}
	else {
		if (flagCountFeatures[4] == 1) {
			this->CountShape(Features_Blob::CenterMassY);
		}
	}
	if (flagFeatures[5] != 0) {
		this->SelectShape(Features_Blob::InertiaX, selectFeaturesLow[5], selectFeaturesHigh[5], flagFeatures[5] == 1);
	}
	else {
		if (flagCountFeatures[5] == 1) {
			this->CountShape(Features_Blob::InertiaX);
		}
	}
	if (flagFeatures[6] != 0) {
		this->SelectShape(Features_Blob::InertiaY, selectFeaturesLow[6], selectFeaturesHigh[6], flagFeatures[6] == 1);
	}
	else {
		if (flagCountFeatures[6] == 1) {
			this->CountShape(Features_Blob::InertiaY);
		}
	}
	if (flagFeatures[7] != 0) {
		this->SelectShape(Features_Blob::InertiaMin, selectFeaturesLow[7], selectFeaturesHigh[7], flagFeatures[7] == 1);
	}
	else {
		if (flagCountFeatures[7] == 1) {
			this->CountShape(Features_Blob::InertiaMin);
		}
	}
	if (flagFeatures[8] != 0) {
		this->SelectShape(Features_Blob::InertiaMax, selectFeaturesLow[8], selectFeaturesHigh[8], flagFeatures[8] == 1);
	}
	else {
		if (flagCountFeatures[8] == 1) {
			this->CountShape(Features_Blob::InertiaMax);
		}
	}
	if (flagFeatures[9] != 0) {
		this->SelectShape(Features_Blob::Elongation, selectFeaturesLow[9], selectFeaturesHigh[9], flagFeatures[9] == 1);
	}
	else {
		if (flagCountFeatures[9] == 1) {
			this->CountShape(Features_Blob::Elongation);
		}
	}
	if (flagFeatures[10] != 0) {
		this->SelectShape(Features_Blob::Angle, selectFeaturesLow[10], selectFeaturesHigh[10], flagFeatures[10] == 1);
	}
	else {
		if (flagCountFeatures[10] == 1) {
			this->CountShape(Features_Blob::Angle);
		}
	}
	if (flagFeatures[11] != 0) {
		this->SelectShape(Features_Blob::ACircularity, selectFeaturesLow[11], selectFeaturesHigh[11], flagFeatures[11] == 1);
	}
	else {
		if (flagCountFeatures[11] == 1) {
			this->CountShape(Features_Blob::ACircularity);
		}
	}
	if (flagFeatures[12] != 0) {
		this->SelectShape(Features_Blob::ACircularityRMS, selectFeaturesLow[12], selectFeaturesHigh[12], flagFeatures[12] == 1);
	}
	else {
		if (flagCountFeatures[12] == 1) {
			this->CountShape(Features_Blob::ACircularityRMS);
		}
	}
	if (flagFeatures[13] != 0) {
		this->SelectShape(Features_Blob::ImageBoundCenterX, selectFeaturesLow[13], selectFeaturesHigh[13], flagFeatures[13] == 1);
	}
	else {
		if (flagCountFeatures[13] == 1) {
			this->CountShape(Features_Blob::ImageBoundCenterX);
		}
	}
	if (flagFeatures[14] != 0) {
		this->SelectShape(Features_Blob::ImageBoundCenterY, selectFeaturesLow[14], selectFeaturesHigh[14], flagFeatures[14] == 1);
	}
	else {
		if (flagCountFeatures[14] == 1) {
			this->CountShape(Features_Blob::ImageBoundCenterY);
		}
	}
	if (flagFeatures[15] != 0) {
		this->SelectShape(Features_Blob::ImageBoundMinX, selectFeaturesLow[15], selectFeaturesHigh[15], flagFeatures[15] == 1);
	}
	else {
		if (flagCountFeatures[15] == 1) {
			this->CountShape(Features_Blob::ImageBoundMinX);
		}
	}
	if (flagFeatures[16] != 0) {
		this->SelectShape(Features_Blob::ImageBoundMaxX, selectFeaturesLow[16], selectFeaturesHigh[16], flagFeatures[16] == 1);
	}
	else {
		if (flagCountFeatures[16] == 1) {
			this->CountShape(Features_Blob::ImageBoundMaxX);
		}
	}
	if (flagFeatures[17] != 0) {
		this->SelectShape(Features_Blob::ImageBoundMinY, selectFeaturesLow[17], selectFeaturesHigh[17], flagFeatures[17] == 1);
	}
	else {
		if (flagCountFeatures[17] == 1) {
			this->CountShape(Features_Blob::ImageBoundMinY);
		}
	}
	if (flagFeatures[18] != 0) {
		this->SelectShape(Features_Blob::ImageBoundMaxY, selectFeaturesLow[18], selectFeaturesHigh[18], flagFeatures[18] == 1);
	}
	else {
		if (flagCountFeatures[18] == 1) {
			this->CountShape(Features_Blob::ImageBoundMaxY);
		}
	}
	if (flagFeatures[19] != 0) {
		this->SelectShape(Features_Blob::ImageBoundWidth, selectFeaturesLow[19], selectFeaturesHigh[19], flagFeatures[19] == 1);
	}
	else {
		if (flagCountFeatures[19] == 1) {
			this->CountShape(Features_Blob::ImageBoundWidth);
		}
	}
	if (flagFeatures[20] != 0) {
		this->SelectShape(Features_Blob::ImageBoundHeight, selectFeaturesLow[20], selectFeaturesHigh[20], flagFeatures[20] == 1);
	}
	else {
		if (flagCountFeatures[20] == 1) {
			this->CountShape(Features_Blob::ImageBoundHeight);
		}
	}
	if (flagFeatures[21] != 0) {
		this->SelectShape(Features_Blob::ImageBoundAspect, selectFeaturesLow[21], selectFeaturesHigh[21], flagFeatures[21] == 1);
	}
	else {
		if (flagCountFeatures[21] == 1) {
			this->CountShape(Features_Blob::ImageBoundAspect);
		}
	}
	if (flagFeatures[22] != 0) {
		this->SelectShape(Features_Blob::BoundCenterX, selectFeaturesLow[22], selectFeaturesHigh[22], flagFeatures[22] == 1);
	}
	else {
		if (flagCountFeatures[22] == 1) {
			this->CountShape(Features_Blob::BoundCenterX);
		}
	}
	if (flagFeatures[23] != 0) {
		this->SelectShape(Features_Blob::BoundCenterY, selectFeaturesLow[23], selectFeaturesHigh[23], flagFeatures[23] == 1);
	}
	else {
		if (flagCountFeatures[23] == 1) {
			this->CountShape(Features_Blob::BoundCenterY);
		}
	}
	if (flagFeatures[24] != 0) {
		this->SelectShape(Features_Blob::BoundWidth, selectFeaturesLow[24], selectFeaturesHigh[24], flagFeatures[24] == 1);
	}
	else {
		if (flagCountFeatures[24] == 1) {
			this->CountShape(Features_Blob::BoundWidth);
		}
	}
	if (flagFeatures[25] != 0) {
		this->SelectShape(Features_Blob::BoundHeight, selectFeaturesLow[25], selectFeaturesHigh[25], flagFeatures[25] == 1);
	}
	else {
		if (flagCountFeatures[25] == 1) {
			this->CountShape(Features_Blob::BoundHeight);
		}
	}
	if (flagFeatures[26] != 0) {
		this->SelectShape(Features_Blob::BoundAspect, selectFeaturesLow[26], selectFeaturesHigh[26], flagFeatures[26] == 1);
	}
	else {
		if (flagCountFeatures[26] == 1) {
			this->CountShape(Features_Blob::BoundAspect);
		}
	}	//新增
	if (flagFeatures[27] != 0) {
		this->SelectShape(Features_Blob::PrincipalBoundCenterX, selectFeaturesLow[27], selectFeaturesHigh[27], flagFeatures[27] == 1);
	}
	else {
		if (flagCountFeatures[27] == 1) {
			this->CountShape(Features_Blob::PrincipalBoundCenterX);
		}
	}
	if (flagFeatures[28] != 0) {
		this->SelectShape(Features_Blob::PrincipalBoundCenterY, selectFeaturesLow[28], selectFeaturesHigh[28], flagFeatures[28] == 1);
	}
	else {
		if (flagCountFeatures[28] == 1) {
			this->CountShape(Features_Blob::PrincipalBoundCenterY);
		}
	}
	if (flagFeatures[29] != 0) {
		this->SelectShape(Features_Blob::PrincipalBoundWidth, selectFeaturesLow[29], selectFeaturesHigh[29], flagFeatures[29] == 1);
	}
	else {
		if (flagCountFeatures[29] == 1) {
			this->CountShape(Features_Blob::PrincipalBoundWidth);
		}
	}
	if (flagFeatures[30] != 0) {
		this->SelectShape(Features_Blob::PrincipalBoundHeight, selectFeaturesLow[30], selectFeaturesHigh[30], flagFeatures[30] == 1);
	}
	else {
		if (flagCountFeatures[30] == 1) {
			this->CountShape(Features_Blob::PrincipalBoundHeight);
		}
	}
	if (flagFeatures[31] != 0) {
		this->SelectShape(Features_Blob::PrincipalBoundAspect, selectFeaturesLow[31], selectFeaturesHigh[31], flagFeatures[31] == 1);
	}
	else {
		if (flagCountFeatures[31] == 1) {
			this->CountShape(Features_Blob::PrincipalBoundAspect);
		}
	}
	if (flagFeatures[32] != 0) {
		this->SelectShape(Features_Blob::MinAreaBoundCenterX, selectFeaturesLow[32], selectFeaturesHigh[32], flagFeatures[32] == 1);
	}
	else {
		if (flagCountFeatures[32] == 1) {
			this->CountShape(Features_Blob::MinAreaBoundCenterX);
		}
	}
	if (flagFeatures[33] != 0) {
		this->SelectShape(Features_Blob::MinAreaBoundCenterY, selectFeaturesLow[33], selectFeaturesHigh[33], flagFeatures[33] == 1);
	}
	else {
		if (flagCountFeatures[33] == 1) {
			this->CountShape(Features_Blob::MinAreaBoundCenterY);
		}
	}
	if (flagFeatures[34] != 0) {
		this->SelectShape(Features_Blob::MinAreaBoundWidth, selectFeaturesLow[34], selectFeaturesHigh[34], flagFeatures[34] == 1);
	}
	else {
		if (flagCountFeatures[34] == 1) {
			this->CountShape(Features_Blob::MinAreaBoundWidth);
		}
	}
	if (flagFeatures[35] != 0) {
		this->SelectShape(Features_Blob::MinAreaBoundHeight, selectFeaturesLow[35], selectFeaturesHigh[35], flagFeatures[35] == 1);
	}
	else {
		if (flagCountFeatures[35] == 1) {
			this->CountShape(Features_Blob::MinAreaBoundHeight);
		}
	}
	if (flagFeatures[36] != 0) {
		this->SelectShape(Features_Blob::MinAreaBoundAspect, selectFeaturesLow[36], selectFeaturesHigh[36], flagFeatures[36]==1);
	}
	else {
		if (flagCountFeatures[36] == 1) {
			this->CountShape(Features_Blob::MinAreaBoundAspect);
		}
	}





	time4 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());





	////zhangyuantest
	//this->connectionsMinAreaConfine.clear();
	//for (contoursofregion& region : this->contoursMinAreaConfine) {
	//	if (region.contourinside) {
	//		for (int i = 0; i < region.contoursinsidenum; i++) {
	//			if (region.contourinside[i].contour) {
	//				delete[] region.contourinside[i].contour;
	//				region.contourinside[i].contour = nullptr;
	//			}
	//		}
	//		delete[] region.contourinside;
	//		region.contourinside = nullptr;
	//	}
	//	if (region.contouroutside.contour) {
	//		delete[] region.contouroutside.contour;
	//		region.contouroutside.contour = nullptr;
	//	}
	//}
	//this->contoursMinAreaConfine.clear();
	//this->IfSelectedContours.clear();
	//this->ContoursSelect.clear();
	//this->ContoursSelectindex.clear();


	//
	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return true;
}



bool InsBlobConnection::run_nomask(cv::Mat& ImageInput) {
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
	this->connections.clear();
	this->connectionsMinAreaConfine.clear();
	if (this->MaxResultsNum > 0) {
		GetConnections_FromBinaryImage(ImageThreshCut, this->connections, this->maskrect.x, this->maskrect.y, this->MaxResultsNum);
	}
	else {
		GetConnections_FromBinaryImage(ImageThreshCut, this->connections, this->maskrect.x, this->maskrect.y);
	}



	time2 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());
	//
	////【实现1】
	//this->connectionsMinAreaConfine.clear();
	//int connectionscount = this->connections.size();
	//for (int i = 0; i < connectionscount; i++) {
	//	if (this->connections[i].area >= AreaMin) {
	//		this->connectionsMinAreaConfine.push_back(this->connections[i]);
	//	}
	//}


	//【实现2】
	int connectionscount = this->connections.size();
	this->connectionsMinAreaConfine.resize(connectionscount);
	int indextemp = 0;
	for (int i = 0; i < connectionscount; i++) {
		if (this->connections[i].area >= AreaMin) {
			this->connectionsMinAreaConfine[indextemp++] = this->connections[i];
		}
	}
	this->connectionsMinAreaConfine.erase(this->connectionsMinAreaConfine.begin() + indextemp, this->connectionsMinAreaConfine.end());



	time3 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//【4】第四步：内外轮廓提取
	//this->IfCountContours = 0;
	if (this->IfCountContours != 0) {
		//getcontoursobject.GetContoursByRegions(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);
		getcontoursobject.GetContoursByRegions_Subpixel(this->connectionsMinAreaConfine, this->contoursMinAreaConfine, 0, 0);

	}
	else {
		this->contoursMinAreaConfine.clear();
		for (int i = 0; i < this->connectionsMinAreaConfine.size(); i++) {
			contoursofregion ct;
			ct.contourinside = NULL;
			ct.contoursinsidenum = 0;
			ct.contouroutside.contourlength = 0;
			ct.contouroutside.contour = NULL;
			this->contoursMinAreaConfine.push_back(ct);
		}
	}



	time4 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());


	//【5】第五步：初始化特征列表
	int Contourssize = this->contoursMinAreaConfine.size();
	//
	this->Areas.clear();
	this->Perimeters.clear();
	this->NumHoles.clear();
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
	this->ContoursSelect = this->contoursMinAreaConfine;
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


	time5 = ((double)cv::getTickCount() - start1) / cv::getTickFrequency() * 1000;
	start1 = static_cast<double>(cv::getTickCount());



	//【7】计算属性及筛选
	{
		if (flagFeatures.size() != 37 || flagCountFeatures.size() != 37 || selectFeaturesLow.size() != 37 || selectFeaturesHigh.size() != 37) {
			this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
			return false;
		}
		if (flagFeatures[0] != 0) {
			this->SelectShape(Features_Blob::Area, selectFeaturesLow[0], selectFeaturesHigh[0], flagFeatures[0] == 1);
		}
		else {
			if (flagCountFeatures[0] == 1) {
				this->CountShape(Features_Blob::Area);
			}
		}
		if (flagFeatures[1] != 0) {
			this->SelectShape(Features_Blob::Perimeter, selectFeaturesLow[1], selectFeaturesHigh[1], flagFeatures[1] == 1);
		}
		else {
			if (flagCountFeatures[1] == 1) {
				this->CountShape(Features_Blob::Perimeter);
			}
		}
		if (flagFeatures[2] != 0) {
			this->SelectShape(Features_Blob::NumHoles, selectFeaturesLow[2], selectFeaturesHigh[2], flagFeatures[2] == 1);
		}
		else {
			if (flagCountFeatures[2] == 1) {
				this->CountShape(Features_Blob::NumHoles);
			}
		}
		if (flagFeatures[3] != 0) {
			this->SelectShape(Features_Blob::CenterMassX, selectFeaturesLow[3], selectFeaturesHigh[3], flagFeatures[3] == 1);
		}
		else {
			if (flagCountFeatures[3] == 1) {
				this->CountShape(Features_Blob::CenterMassX);
			}
		}
		if (flagFeatures[4] != 0) {
			this->SelectShape(Features_Blob::CenterMassY, selectFeaturesLow[4], selectFeaturesHigh[4], flagFeatures[4] == 1);
		}
		else {
			if (flagCountFeatures[4] == 1) {
				this->CountShape(Features_Blob::CenterMassY);
			}
		}
		if (flagFeatures[5] != 0) {
			this->SelectShape(Features_Blob::InertiaX, selectFeaturesLow[5], selectFeaturesHigh[5], flagFeatures[5] == 1);
		}
		else {
			if (flagCountFeatures[5] == 1) {
				this->CountShape(Features_Blob::InertiaX);
			}
		}
		if (flagFeatures[6] != 0) {
			this->SelectShape(Features_Blob::InertiaY, selectFeaturesLow[6], selectFeaturesHigh[6], flagFeatures[6] == 1);
		}
		else {
			if (flagCountFeatures[6] == 1) {
				this->CountShape(Features_Blob::InertiaY);
			}
		}
		if (flagFeatures[7] != 0) {
			this->SelectShape(Features_Blob::InertiaMin, selectFeaturesLow[7], selectFeaturesHigh[7], flagFeatures[7] == 1);
		}
		else {
			if (flagCountFeatures[7] == 1) {
				this->CountShape(Features_Blob::InertiaMin);
			}
		}
		if (flagFeatures[8] != 0) {
			this->SelectShape(Features_Blob::InertiaMax, selectFeaturesLow[8], selectFeaturesHigh[8], flagFeatures[8] == 1);
		}
		else {
			if (flagCountFeatures[8] == 1) {
				this->CountShape(Features_Blob::InertiaMax);
			}
		}
		if (flagFeatures[9] != 0) {
			this->SelectShape(Features_Blob::Elongation, selectFeaturesLow[9], selectFeaturesHigh[9], flagFeatures[9] == 1);
		}
		else {
			if (flagCountFeatures[9] == 1) {
				this->CountShape(Features_Blob::Elongation);
			}
		}
		if (flagFeatures[10] != 0) {
			this->SelectShape(Features_Blob::Angle, selectFeaturesLow[10], selectFeaturesHigh[10], flagFeatures[10] == 1);
		}
		else {
			if (flagCountFeatures[10] == 1) {
				this->CountShape(Features_Blob::Angle);
			}
		}
		if (flagFeatures[11] != 0) {
			this->SelectShape(Features_Blob::ACircularity, selectFeaturesLow[11], selectFeaturesHigh[11], flagFeatures[11] == 1);
		}
		else {
			if (flagCountFeatures[11] == 1) {
				this->CountShape(Features_Blob::ACircularity);
			}
		}
		if (flagFeatures[12] != 0) {
			this->SelectShape(Features_Blob::ACircularityRMS, selectFeaturesLow[12], selectFeaturesHigh[12], flagFeatures[12] == 1);
		}
		else {
			if (flagCountFeatures[12] == 1) {
				this->CountShape(Features_Blob::ACircularityRMS);
			}
		}
		if (flagFeatures[13] != 0) {
			this->SelectShape(Features_Blob::ImageBoundCenterX, selectFeaturesLow[13], selectFeaturesHigh[13], flagFeatures[13] == 1);
		}
		else {
			if (flagCountFeatures[13] == 1) {
				this->CountShape(Features_Blob::ImageBoundCenterX);
			}
		}
		if (flagFeatures[14] != 0) {
			this->SelectShape(Features_Blob::ImageBoundCenterY, selectFeaturesLow[14], selectFeaturesHigh[14], flagFeatures[14] == 1);
		}
		else {
			if (flagCountFeatures[14] == 1) {
				this->CountShape(Features_Blob::ImageBoundCenterY);
			}
		}
		if (flagFeatures[15] != 0) {
			this->SelectShape(Features_Blob::ImageBoundMinX, selectFeaturesLow[15], selectFeaturesHigh[15], flagFeatures[15] == 1);
		}
		else {
			if (flagCountFeatures[15] == 1) {
				this->CountShape(Features_Blob::ImageBoundMinX);
			}
		}
		if (flagFeatures[16] != 0) {
			this->SelectShape(Features_Blob::ImageBoundMaxX, selectFeaturesLow[16], selectFeaturesHigh[16], flagFeatures[16] == 1);
		}
		else {
			if (flagCountFeatures[16] == 1) {
				this->CountShape(Features_Blob::ImageBoundMaxX);
			}
		}
		if (flagFeatures[17] != 0) {
			this->SelectShape(Features_Blob::ImageBoundMinY, selectFeaturesLow[17], selectFeaturesHigh[17], flagFeatures[17] == 1);
		}
		else {
			if (flagCountFeatures[17] == 1) {
				this->CountShape(Features_Blob::ImageBoundMinY);
			}
		}
		if (flagFeatures[18] != 0) {
			this->SelectShape(Features_Blob::ImageBoundMaxY, selectFeaturesLow[18], selectFeaturesHigh[18], flagFeatures[18] == 1);
		}
		else {
			if (flagCountFeatures[18] == 1) {
				this->CountShape(Features_Blob::ImageBoundMaxY);
			}
		}
		if (flagFeatures[19] != 0) {
			this->SelectShape(Features_Blob::ImageBoundWidth, selectFeaturesLow[19], selectFeaturesHigh[19], flagFeatures[19] == 1);
		}
		else {
			if (flagCountFeatures[19] == 1) {
				this->CountShape(Features_Blob::ImageBoundWidth);
			}
		}
		if (flagFeatures[20] != 0) {
			this->SelectShape(Features_Blob::ImageBoundHeight, selectFeaturesLow[20], selectFeaturesHigh[20], flagFeatures[20] == 1);
		}
		else {
			if (flagCountFeatures[20] == 1) {
				this->CountShape(Features_Blob::ImageBoundHeight);
			}
		}
		if (flagFeatures[21] != 0) {
			this->SelectShape(Features_Blob::ImageBoundAspect, selectFeaturesLow[21], selectFeaturesHigh[21], flagFeatures[21] == 1);
		}
		else {
			if (flagCountFeatures[21] == 1) {
				this->CountShape(Features_Blob::ImageBoundAspect);
			}
		}
		if (flagFeatures[22] != 0) {
			this->SelectShape(Features_Blob::BoundCenterX, selectFeaturesLow[22], selectFeaturesHigh[22], flagFeatures[22] == 1);
		}
		else {
			if (flagCountFeatures[22] == 1) {
				this->CountShape(Features_Blob::BoundCenterX);
			}
		}
		if (flagFeatures[23] != 0) {
			this->SelectShape(Features_Blob::BoundCenterY, selectFeaturesLow[23], selectFeaturesHigh[23], flagFeatures[23] == 1);
		}
		else {
			if (flagCountFeatures[23] == 1) {
				this->CountShape(Features_Blob::BoundCenterY);
			}
		}
		if (flagFeatures[24] != 0) {
			this->SelectShape(Features_Blob::BoundWidth, selectFeaturesLow[24], selectFeaturesHigh[24], flagFeatures[24] == 1);
		}
		else {
			if (flagCountFeatures[24] == 1) {
				this->CountShape(Features_Blob::BoundWidth);
			}
		}
		if (flagFeatures[25] != 0) {
			this->SelectShape(Features_Blob::BoundHeight, selectFeaturesLow[25], selectFeaturesHigh[25], flagFeatures[25] == 1);
		}
		else {
			if (flagCountFeatures[25] == 1) {
				this->CountShape(Features_Blob::BoundHeight);
			}
		}
		if (flagFeatures[26] != 0) {
			this->SelectShape(Features_Blob::BoundAspect, selectFeaturesLow[26], selectFeaturesHigh[26], flagFeatures[26] == 1);
		}
		else {
			if (flagCountFeatures[26] == 1) {
				this->CountShape(Features_Blob::BoundAspect);
			}
		}	//新增
		if (flagFeatures[27] != 0) {
			this->SelectShape(Features_Blob::PrincipalBoundCenterX, selectFeaturesLow[27], selectFeaturesHigh[27], flagFeatures[27] == 1);
		}
		else {
			if (flagCountFeatures[27] == 1) {
				this->CountShape(Features_Blob::PrincipalBoundCenterX);
			}
		}
		if (flagFeatures[28] != 0) {
			this->SelectShape(Features_Blob::PrincipalBoundCenterY, selectFeaturesLow[28], selectFeaturesHigh[28], flagFeatures[28] == 1);
		}
		else {
			if (flagCountFeatures[28] == 1) {
				this->CountShape(Features_Blob::PrincipalBoundCenterY);
			}
		}
		if (flagFeatures[29] != 0) {
			this->SelectShape(Features_Blob::PrincipalBoundWidth, selectFeaturesLow[29], selectFeaturesHigh[29], flagFeatures[29] == 1);
		}
		else {
			if (flagCountFeatures[29] == 1) {
				this->CountShape(Features_Blob::PrincipalBoundWidth);
			}
		}
		if (flagFeatures[30] != 0) {
			this->SelectShape(Features_Blob::PrincipalBoundHeight, selectFeaturesLow[30], selectFeaturesHigh[30], flagFeatures[30] == 1);
		}
		else {
			if (flagCountFeatures[30] == 1) {
				this->CountShape(Features_Blob::PrincipalBoundHeight);
			}
		}
		if (flagFeatures[31] != 0) {
			this->SelectShape(Features_Blob::PrincipalBoundAspect, selectFeaturesLow[31], selectFeaturesHigh[31], flagFeatures[31] == 1);
		}
		else {
			if (flagCountFeatures[31] == 1) {
				this->CountShape(Features_Blob::PrincipalBoundAspect);
			}
		}
		if (flagFeatures[32] != 0) {
			this->SelectShape(Features_Blob::MinAreaBoundCenterX, selectFeaturesLow[32], selectFeaturesHigh[32], flagFeatures[32] == 1);
		}
		else {
			if (flagCountFeatures[32] == 1) {
				this->CountShape(Features_Blob::MinAreaBoundCenterX);
			}
		}
		if (flagFeatures[33] != 0) {
			this->SelectShape(Features_Blob::MinAreaBoundCenterY, selectFeaturesLow[33], selectFeaturesHigh[33], flagFeatures[33] == 1);
		}
		else {
			if (flagCountFeatures[33] == 1) {
				this->CountShape(Features_Blob::MinAreaBoundCenterY);
			}
		}
		if (flagFeatures[34] != 0) {
			this->SelectShape(Features_Blob::MinAreaBoundWidth, selectFeaturesLow[34], selectFeaturesHigh[34], flagFeatures[34] == 1);
		}
		else {
			if (flagCountFeatures[34] == 1) {
				this->CountShape(Features_Blob::MinAreaBoundWidth);
			}
		}
		if (flagFeatures[35] != 0) {
			this->SelectShape(Features_Blob::MinAreaBoundHeight, selectFeaturesLow[35], selectFeaturesHigh[35], flagFeatures[35] == 1);
		}
		else {
			if (flagCountFeatures[35] == 1) {
				this->CountShape(Features_Blob::MinAreaBoundHeight);
			}
		}
		if (flagFeatures[36] != 0) {
			this->SelectShape(Features_Blob::MinAreaBoundAspect, selectFeaturesLow[36], selectFeaturesHigh[36], flagFeatures[36] == 1);
		}
		else {
			if (flagCountFeatures[36] == 1) {
				this->CountShape(Features_Blob::MinAreaBoundAspect);
			}
		}
	}

	//
	this->ProcessingTime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	return true;
}







double InsBlobConnection::getProcessingTime() {
	return this->ProcessingTime;
}
