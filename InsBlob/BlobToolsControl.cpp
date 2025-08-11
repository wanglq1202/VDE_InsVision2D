#include "pch.h"
#include"BlobTools.h"


InsBlob::InsBlob() {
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
	this->flagDisplaybydll = 1;
	//
	this->morphologylist.clear();
	//
	vector<int> tempflag(20,0);
	this->flagFeatures= tempflag;
	this->flagCountFeatures = tempflag;
	vector<double> tempvalue(20, 0);
	this->selectFeaturesLow = tempvalue;
	this->selectFeaturesHigh = tempvalue;
	//
	this->AreaMin = 0;
	this->MaxResultsNum = 0;


	//__m128i fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	//__m128i foresrli = _mm_srli_epi16(fore, 8);
	//__m128i back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	//__m128i backsrli = _mm_srli_epi16(back, 8);
	threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数

	//__m256i back_256 = _mm256_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	//__m256i backsrli_256 = _mm256_srli_epi16(back_256, 8);
	//__m256i fore_256 = _mm256_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg);
	//__m256i foresrli_256 = _mm256_srli_epi16(fore_256, 8);
	threshlow_256 = _mm256_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_256 = _mm256_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数


}



InsBlob::InsBlob(ParamNamesBlob params) {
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
	this->flagDisplaybydll = params.flagDisplaybydll_Blob;
	//
	this->morphologylist.clear();
	for (int i = 0; i < params.morphologylistlength_Blob;i++) {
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
	//__m128i fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	//__m128i foresrli = _mm_srli_epi16(fore, 8);
	//__m128i back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	//__m128i backsrli = _mm_srli_epi16(back, 8);
	threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数

	//__m256i back_256 = _mm256_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	//__m256i backsrli_256 = _mm256_srli_epi16(back_256, 8);
	//__m256i fore_256 = _mm256_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg);
	//__m256i foresrli_256 = _mm256_srli_epi16(fore_256, 8);
	threshlow_256 = _mm256_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_256 = _mm256_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数
}


//
void  InsBlob::SetParameters(ParamNamesBlob params) {
	double start, time;
	start = static_cast<double>(getTickCount());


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
	this->flagDisplaybydll = params.flagDisplaybydll_Blob;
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
	//__m128i fore = _mm_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg); // 16个16位无符号整数
	//__m128i foresrli = _mm_srli_epi16(fore, 8);
	//__m128i back = _mm_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	//__m128i backsrli = _mm_srli_epi16(back, 8);
	threshlow = _mm_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh = _mm_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数

	//__m256i back_256 = _mm256_set_epi8(GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg,
	//	GrayBg, GrayBg, GrayBg, GrayBg); // 16个16位无符号整数
	//__m256i backsrli_256 = _mm256_srli_epi16(back_256, 8);
	//__m256i fore_256 = _mm256_set_epi8(GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg,
	//	GrayFg, GrayFg, GrayFg, GrayFg);
	//__m256i foresrli_256 = _mm256_srli_epi16(fore_256, 8);
	threshlow_256 = _mm256_set_epi8(ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow,
		ThreshLow, ThreshLow, ThreshLow, ThreshLow); // 16个16位无符号整数
	threshhigh_256 = _mm256_set_epi8(ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh,
		ThreshHigh, ThreshHigh, ThreshHigh, ThreshHigh); // 16个16位无符号整数


	time = ((double)getTickCount() - start) / getTickFrequency() * 1000;
	return;
}



//【读图1】

//【！！！】工具总运行函数
//bool  BlobTools::run(Mat& ImageInput) {
//
//
//	double start0 = static_cast<double>(getTickCount());
//
//	double start = static_cast<double>(getTickCount());
//	double time1, time2, time3, time4, time5;
//
//	if (ImageInput.rows==0 || ImageInput.cols == 0) {
//		this->ProcessingTime = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//		return false;
//	}
//	//【在调用run函数前如有需要，提前绘制mask图像】
//	//【1】第一步：图像二值化
//	//0.固定单阈值分割    1.固定双阈值分割   2.局部阈值分割   3.相对阈值分割    4.自动阈值分割（otsu）
//	//Mat ImageThreshCut;
//	if (this->ThresholdType == 0) {
//		//固定单阈值分割
//		this->ThresholdHardAbs_Single(ImageInput);
//	}
//	else if(this->ThresholdType == 1) {
//		//固定双阈值分割
//		this->ThresholdHardAbs_Double(ImageInput);
//	}
//	else if (this->ThresholdType == 2) {
//		//局部阈值分割
//		this->DynThreshold(ImageInput);
//	}
//	else if (this->ThresholdType == 3) {
//		//相对阈值分割
//		this->ThresholdHardRela(ImageInput);
//	}
//	else if(this->ThresholdType == 4) {
//		//自动阈值分割
//		this->ThresholdHardAuto(ImageInput);
//	}
//	else {
//		//缺省：固定单阈值分割
//		this->ThresholdHardAbs_Single(ImageInput);
//	}
//
//
//	time1 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//	//【2】第二步：形态学处理
//	//0：erode水平、1：erode竖直 、2：erode方形
//	//3：dilate水平 、4：dilate竖直 、5：dilate方形
//	//6：close水平 、7：close竖直 、8：close方形
//	//9：opencv水平 、10：opencv竖直 、11：opencv方形
//
//	//【20230610】
//	//CloseSquare();
//	//CloseSquare();
//	//OpenSquare();
//	//OpenSquare();
//
//	//
//	Mat ImageThreshCut = ImageThresh;
//	for (int i = 0; i < this->morphologylist.size();i++) {
//		if (morphologylist[i]==0) {
//			ErodeHori(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 1) {
//			ErodeVert(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 2) {
//			ErodeSquare(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 3) {
//			DilateHori(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 4) {
//			DilateVert(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 5) {
//			DilateSquare(ImageThreshCut);
//		}
//
//		else if (morphologylist[i] == 6) {
//			CloseHori(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 7) {
//			CloseVert(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 8) {
//			CloseSquare(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 9) {
//			OpenHori(ImageThreshCut);
//		}
//		else if (morphologylist[i] == 10) {
//			OpenVert(ImageThreshCut);
//		}
//		else {
//			OpenSquare(ImageThreshCut);
//		}
//	}
//
//
//	//【3】第三步：轮廓提取
//	//this->AreaMin = 10;
//	
//
//
//	GetContours(ImageThreshCut);
//
//	time2 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//	this->CountArea();
//
//	time3 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//	this->CountCenter();
//
//
//	time4 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//
//	//【4】第四步：计算属性及筛选
//	if (flagFeatures.size() != 21 || flagCountFeatures.size()!=21 || selectFeaturesLow.size() != 21 || selectFeaturesHigh.size() != 21) {
//		this->ProcessingTime = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//		return false;
//	}
//	if (flagFeatures[0] == 1) {
//		this->SelectShape(ParamNames::Area, selectFeaturesLow[0], selectFeaturesHigh[0]);
//	}
//	else {
//		if (flagCountFeatures[0] == 1) {
//			this->CountShape(ParamNames::Area);
//		}
//	}
//	if (flagFeatures[1] == 1) {
//		this->SelectShape(ContLength, selectFeaturesLow[1], selectFeaturesHigh[1]);
//	}
//	else {
//		if (flagCountFeatures[1] == 1) {
//			this->CountShape(ParamNames::ContLength);
//		}
//	}
//	if (flagFeatures[2] == 1) {
//		this->SelectShape(Row, selectFeaturesLow[2], selectFeaturesHigh[2]);
//	}
//	else {
//		if (flagCountFeatures[2] == 1) {
//			this->CountShape(ParamNames::Row);
//		}
//	}
//	if (flagFeatures[3] == 1) {
//		this->SelectShape(Column, selectFeaturesLow[3], selectFeaturesHigh[3]);
//	}
//	else {
//		if (flagCountFeatures[3] == 1) {
//			this->CountShape(ParamNames::Column);
//		}
//	}
//	if (flagFeatures[4] == 1) {
//		this->SelectShape(Width, selectFeaturesLow[4], selectFeaturesHigh[4]);
//	}
//	else {
//		if (flagCountFeatures[4] == 1) {
//			this->CountShape(ParamNames::Width);
//		}
//	}
//	if (flagFeatures[5] == 1) {
//		this->SelectShape(Height, selectFeaturesLow[5], selectFeaturesHigh[5]);
//	}
//	else {
//		if (flagCountFeatures[5] == 1) {
//			this->CountShape(ParamNames::Height);
//		}
//	}
//	if (flagFeatures[6] == 1) {
//		this->SelectShape(Row1, selectFeaturesLow[6], selectFeaturesHigh[6]);
//	}
//	else {
//		if (flagCountFeatures[6] == 1) {
//			this->CountShape(ParamNames::Row1);
//		}
//	}
//	if (flagFeatures[7] == 1) {
//		this->SelectShape(Column1, selectFeaturesLow[7], selectFeaturesHigh[7]);
//	}
//	else {
//		if (flagCountFeatures[7] == 1) {
//			this->CountShape(ParamNames::Column1);
//		}
//	}
//	if (flagFeatures[8] == 1) {
//		this->SelectShape(Row2, selectFeaturesLow[8], selectFeaturesHigh[8]);
//	}
//	else {
//		if (flagCountFeatures[8] == 1) {
//			this->CountShape(ParamNames::Row2);
//		}
//	}
//	if (flagFeatures[9] == 1) {
//		this->SelectShape(Column2, selectFeaturesLow[9], selectFeaturesHigh[9]);
//	}
//	else {
//		if (flagCountFeatures[9] == 1) {
//			this->CountShape(ParamNames::Column2);
//		}
//	}
//	if (flagFeatures[10] == 1) {
//		this->SelectShape(Circularity, selectFeaturesLow[10], selectFeaturesHigh[10]);
//	}
//	else {
//		if (flagCountFeatures[10] == 1) {
//			this->CountShape(ParamNames::Circularity);
//		}
//	}
//	if (flagFeatures[11] == 1) {
//		this->SelectShape(Convexity, selectFeaturesLow[11], selectFeaturesHigh[11]);
//	}
//	else {
//		if (flagCountFeatures[11] == 1) {
//			this->CountShape(ParamNames::Convexity);
//		}
//	}
//	if (flagFeatures[12] == 1) {
//		this->SelectShape(Rect2_Phi, selectFeaturesLow[12], selectFeaturesHigh[12]);
//	}
//	else {
//		if (flagCountFeatures[12] == 1) {
//			this->CountShape(ParamNames::Rect2_Phi);
//		}
//	}
//	if (flagFeatures[13] == 1) {
//		this->SelectShape(Rect2_Len1, selectFeaturesLow[13], selectFeaturesHigh[13]);
//	}
//	else {
//		if (flagCountFeatures[13] == 1) {
//			this->CountShape(ParamNames::Rect2_Len1);
//		}
//	}
//	if (flagFeatures[14] == 1) {
//		this->SelectShape(Rect2_Len2, selectFeaturesLow[14], selectFeaturesHigh[14]);
//	}
//	else {
//		if (flagCountFeatures[14] == 1) {
//			this->CountShape(ParamNames::Rect2_Len2);
//		}
//	}
//	if (flagFeatures[15] == 1) {
//		this->SelectShape(Holes_Num, selectFeaturesLow[15], selectFeaturesHigh[15]);
//	}
//	else {
//		if (flagCountFeatures[15] == 1) {
//			this->CountShape(ParamNames::Holes_Num);
//		}
//	}
//	if (flagFeatures[16] == 1) {
//		this->SelectShape(Area_Holes, selectFeaturesLow[16], selectFeaturesHigh[16]);
//	}
//	else {
//		if (flagCountFeatures[16] == 1) {
//			this->CountShape(ParamNames::Area_Holes);
//		}
//	}
//	if (flagFeatures[17] == 1) {
//		this->SelectShape(Bounding_Contlength, selectFeaturesLow[17], selectFeaturesHigh[17]);
//	}
//	else {
//		if (flagCountFeatures[17] == 1) {
//			this->CountShape(ParamNames::Bounding_Contlength);
//		}
//	}
//	if (flagFeatures[18] == 1) {
//		this->SelectShape(Outer_Radius, selectFeaturesLow[18], selectFeaturesHigh[18]);
//	}
//	else {
//		if (flagCountFeatures[18] == 1) {
//			this->CountShape(ParamNames::Outer_Radius);
//		}
//	}
//	if (flagFeatures[19] == 1) {
//		this->SelectShape(Inner_Radius, selectFeaturesLow[19], selectFeaturesHigh[19]);
//	}
//	else {
//		if (flagCountFeatures[19] == 1) {
//			this->CountShape(ParamNames::Inner_Radius);
//		}
//	}
//	if (flagFeatures[20] == 1) {
//		//lowvalue大于0：1 
//	    //lowvalue小于0:0
//		this->SelectShape(Connectivity_Label, selectFeaturesLow[20]>0);
//	}
//	else {
//		if (flagCountFeatures[20] == 1) {
//			this->CountShape(ParamNames::Connectivity_Label);
//		}
//	}
//
//
//	time5 = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//	start = static_cast<double>(getTickCount());
//
//
//	this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
//	return true;
//}






bool  InsBlob::run_mask(Mat& ImageInput) {


	double start0 = static_cast<double>(getTickCount());

	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
		return false;
	}
	//【在调用run函数前如有需要，提前绘制mask图像】
	//【1】第一步：图像二值化
	//0.固定单阈值分割    1.固定双阈值分割   2.局部阈值分割   3.相对阈值分割    4.自动阈值分割（otsu）
	
	//
	//threshold(this->ImageMaskCut, this->ImageMaskCut,0,255,THRESH_BINARY);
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

	//【20230610】
	//CloseSquare();
	//CloseSquare();
	//OpenSquare();
	//OpenSquare();

	//
	Mat ImageThreshCut = ImageThresh;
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


	//【3】第三步：轮廓提取
	//this->AreaMin = 10;



	GetContours(ImageThreshCut);

	this->CountArea();

	this->CountCenter();



	//【4】第四步：计算属性及筛选
	if (flagFeatures.size() != 28 || flagCountFeatures.size() != 28 || selectFeaturesLow.size() != 28 || selectFeaturesHigh.size() != 28) {
		this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
		return false;
	}
	if (flagFeatures[0] == 1) {
		this->SelectShape(ParamNames::Area, selectFeaturesLow[0], selectFeaturesHigh[0]);
	}
	else {
		if (flagCountFeatures[0] == 1) {
			this->CountShape(ParamNames::Area);
		}
	}
	if (flagFeatures[1] == 1) {
		this->SelectShape(ParamNames::Perimeter, selectFeaturesLow[1], selectFeaturesHigh[1]);
	}
	else {
		if (flagCountFeatures[1] == 1) {
			this->CountShape(ParamNames::Perimeter);
		}
	}
	if (flagFeatures[2] == 1) {
		this->SelectShape(ParamNames::NumChildren, selectFeaturesLow[2], selectFeaturesHigh[2]);
	}
	else {
		if (flagCountFeatures[2] == 1) {
			this->CountShape(ParamNames::NumChildren);
		}
	}
	if (flagFeatures[3] == 1) {
		this->SelectShape(ParamNames::CenterMassX, selectFeaturesLow[3], selectFeaturesHigh[3]);
	}
	else {
		if (flagCountFeatures[3] == 1) {
			this->CountShape(ParamNames::CenterMassX);
		}
	}
	if (flagFeatures[4] == 1) {
		this->SelectShape(ParamNames::CenterMassY, selectFeaturesLow[4], selectFeaturesHigh[4]);
	}
	else {
		if (flagCountFeatures[4] == 1) {
			this->CountShape(ParamNames::CenterMassY);
		}
	}
	if (flagFeatures[5] == 1) {
		this->SelectShape(ParamNames::InertiaX, selectFeaturesLow[5], selectFeaturesHigh[5]);
	}
	else {
		if (flagCountFeatures[5] == 1) {
			this->CountShape(ParamNames::InertiaX);
		}
	}
	if (flagFeatures[6] == 1) {
		this->SelectShape(ParamNames::InertiaY, selectFeaturesLow[6], selectFeaturesHigh[6]);
	}
	else {
		if (flagCountFeatures[6] == 1) {
			this->CountShape(ParamNames::InertiaY);
		}
	}
	if (flagFeatures[7] == 1) {
		this->SelectShape(ParamNames::InertiaMin, selectFeaturesLow[7], selectFeaturesHigh[7]);
	}
	else {
		if (flagCountFeatures[7] == 1) {
			this->CountShape(ParamNames::InertiaMin);
		}
	}
	if (flagFeatures[8] == 1) {
		this->SelectShape(ParamNames::InertiaMax, selectFeaturesLow[8], selectFeaturesHigh[8]);
	}
	else {
		if (flagCountFeatures[8] == 1) {
			this->CountShape(ParamNames::InertiaMax);
		}
	}
	if (flagFeatures[9] == 1) {
		this->SelectShape(ParamNames::Elongation, selectFeaturesLow[9], selectFeaturesHigh[9]);
	}
	else {
		if (flagCountFeatures[9] == 1) {
			this->CountShape(ParamNames::Elongation);
		}
	}
	if (flagFeatures[10] == 1) {
		this->SelectShape(ParamNames::Angle, selectFeaturesLow[10], selectFeaturesHigh[10]);
	}
	else {
		if (flagCountFeatures[10] == 1) {
			this->CountShape(ParamNames::Angle);
		}
	}
	if (flagFeatures[11] == 1) {
		this->SelectShape(ParamNames::ACircularity, selectFeaturesLow[11], selectFeaturesHigh[11]);
	}
	else {
		if (flagCountFeatures[11] == 1) {
			this->CountShape(ParamNames::ACircularity);
		}
	}
	if (flagFeatures[12] == 1) {
		this->SelectShape(ParamNames::ACircularityRMS, selectFeaturesLow[12], selectFeaturesHigh[12]);
	}
	else {
		if (flagCountFeatures[12] == 1) {
			this->CountShape(ParamNames::ACircularityRMS);
		}
	}
	if (flagFeatures[13] == 1) {
		this->SelectShape(ParamNames::ImageBoundCenterX, selectFeaturesLow[13], selectFeaturesHigh[13]);
	}
	else {
		if (flagCountFeatures[13] == 1) {
			this->CountShape(ParamNames::ImageBoundCenterX);
		}
	}
	if (flagFeatures[14] == 1) {
		this->SelectShape(ParamNames::ImageBoundCenterY, selectFeaturesLow[14], selectFeaturesHigh[14]);
	}
	else {
		if (flagCountFeatures[14] == 1) {
			this->CountShape(ParamNames::ImageBoundCenterY);
		}
	}
	if (flagFeatures[15] == 1) {
		this->SelectShape(ParamNames::ImageBoundMinX, selectFeaturesLow[15], selectFeaturesHigh[15]);
	}
	else {
		if (flagCountFeatures[15] == 1) {
			this->CountShape(ParamNames::ImageBoundMinX);
		}
	}
	if (flagFeatures[16] == 1) {
		this->SelectShape(ParamNames::ImageBoundMaxX, selectFeaturesLow[16], selectFeaturesHigh[16]);
	}
	else {
		if (flagCountFeatures[16] == 1) {
			this->CountShape(ParamNames::ImageBoundMaxX);
		}
	}
	if (flagFeatures[17] == 1) {
		this->SelectShape(ParamNames::ImageBoundMinY, selectFeaturesLow[17], selectFeaturesHigh[17]);
	}
	else {
		if (flagCountFeatures[17] == 1) {
			this->CountShape(ParamNames::ImageBoundMinY);
		}
	}
	if (flagFeatures[18] == 1) {
		this->SelectShape(ParamNames::ImageBoundMaxY, selectFeaturesLow[18], selectFeaturesHigh[18]);
	}
	else {
		if (flagCountFeatures[18] == 1) {
			this->CountShape(ParamNames::ImageBoundMaxY);
		}
	}
	if (flagFeatures[19] == 1) {
		this->SelectShape(ParamNames::ImageBoundWidth, selectFeaturesLow[19], selectFeaturesHigh[19]);
	}
	else {
		if (flagCountFeatures[19] == 1) {
			this->CountShape(ParamNames::ImageBoundWidth);
		}
	}
	if (flagFeatures[20] == 1) {
		this->SelectShape(ParamNames::ImageBoundHeight, selectFeaturesLow[20], selectFeaturesHigh[20]);
	}
	else {
		if (flagCountFeatures[20] == 1) {
			this->CountShape(ParamNames::ImageBoundHeight);
		}
	}
	if (flagFeatures[21] == 1) {
		this->SelectShape(ParamNames::ImageBoundAspect, selectFeaturesLow[21], selectFeaturesHigh[21]);
	}
	else {
		if (flagCountFeatures[21] == 1) {
			this->CountShape(ParamNames::ImageBoundAspect);
		}
	}
	if (flagFeatures[22] == 1) {
		this->SelectShape(ParamNames::BoundCenterX, selectFeaturesLow[22], selectFeaturesHigh[22]);
	}
	else {
		if (flagCountFeatures[22] == 1) {
			this->CountShape(ParamNames::BoundCenterX);
		}
	}
	if (flagFeatures[23] == 1) {
		this->SelectShape(ParamNames::BoundCenterY, selectFeaturesLow[23], selectFeaturesHigh[23]);
	}
	else {
		if (flagCountFeatures[23] == 1) {
			this->CountShape(ParamNames::BoundCenterY);
		}
	}
	if (flagFeatures[24] == 1) {
		this->SelectShape(ParamNames::BoundWidth, selectFeaturesLow[24], selectFeaturesHigh[24]);
	}
	else {
		if (flagCountFeatures[24] == 1) {
			this->CountShape(ParamNames::BoundWidth);
		}
	}
	if (flagFeatures[25] == 1) {
		this->SelectShape(ParamNames::BoundHeight, selectFeaturesLow[25], selectFeaturesHigh[25]);
	}
	else {
		if (flagCountFeatures[25] == 1) {
			this->CountShape(ParamNames::BoundHeight);
		}
	}
	if (flagFeatures[26] == 1) {
		this->SelectShape(ParamNames::BoundAspect, selectFeaturesLow[26], selectFeaturesHigh[26]);
	}
	else {
		if (flagCountFeatures[26] == 1) {
			this->CountShape(ParamNames::BoundAspect);
		}
	}
	if (flagFeatures[27] == 1) {
		//lowvalue大于0：1 
		//lowvalue小于0:0
		this->SelectShape(ParamNames::ConnectivityLabel, selectFeaturesLow[27] > 0);
	}
	else {
		if (flagCountFeatures[27] == 1) {
			this->CountShape(ParamNames::ConnectivityLabel);
		}
	}

	this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
	return true;
}








bool  InsBlob::run_nomask(Mat& ImageInput) {


	double start0 = static_cast<double>(getTickCount());

	if (ImageInput.rows == 0 || ImageInput.cols == 0) {
		this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
		return false;
	}
	//【在调用run函数前如有需要，提前绘制mask图像】
	//【1】第一步：图像二值化
	//0.固定单阈值分割    1.固定双阈值分割   2.局部阈值分割   3.相对阈值分割    4.自动阈值分割（otsu）

	//
	//threshold(this->ImageMaskCut, this->ImageMaskCut,0,255,THRESH_BINARY);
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

	Mat ImageThreshCut = ImageThresh;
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


	//【3】第三步：轮廓提取
	//this->AreaMin = 10;



	GetContours(ImageThreshCut);

	this->CountArea();

	this->CountCenter();



	//【4】第四步：计算属性及筛选
	if (flagFeatures.size() != 28 || flagCountFeatures.size() != 28 || selectFeaturesLow.size() != 28 || selectFeaturesHigh.size() != 28) {
		this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
		return false;
	}
	if (flagFeatures[0] == 1) {
		this->SelectShape(ParamNames::Area, selectFeaturesLow[0], selectFeaturesHigh[0]);
	}
	else {
		if (flagCountFeatures[0] == 1) {
			this->CountShape(ParamNames::Area);
		}
	}
	if (flagFeatures[1] == 1) {
		this->SelectShape(ParamNames::Perimeter, selectFeaturesLow[1], selectFeaturesHigh[1]);
	}
	else {
		if (flagCountFeatures[1] == 1) {
			this->CountShape(ParamNames::Perimeter);
		}
	}
	if (flagFeatures[2] == 1) {
		this->SelectShape(ParamNames::NumChildren, selectFeaturesLow[2], selectFeaturesHigh[2]);
	}
	else {
		if (flagCountFeatures[2] == 1) {
			this->CountShape(ParamNames::NumChildren);
		}
	}
	if (flagFeatures[3] == 1) {
		this->SelectShape(ParamNames::CenterMassX, selectFeaturesLow[3], selectFeaturesHigh[3]);
	}
	else {
		if (flagCountFeatures[3] == 1) {
			this->CountShape(ParamNames::CenterMassX);
		}
	}
	if (flagFeatures[4] == 1) {
		this->SelectShape(ParamNames::CenterMassY, selectFeaturesLow[4], selectFeaturesHigh[4]);
	}
	else {
		if (flagCountFeatures[4] == 1) {
			this->CountShape(ParamNames::CenterMassY);
		}
	}
	if (flagFeatures[5] == 1) {
		this->SelectShape(ParamNames::InertiaX, selectFeaturesLow[5], selectFeaturesHigh[5]);
	}
	else {
		if (flagCountFeatures[5] == 1) {
			this->CountShape(ParamNames::InertiaX);
		}
	}
	if (flagFeatures[6] == 1) {
		this->SelectShape(ParamNames::InertiaY, selectFeaturesLow[6], selectFeaturesHigh[6]);
	}
	else {
		if (flagCountFeatures[6] == 1) {
			this->CountShape(ParamNames::InertiaY);
		}
	}
	if (flagFeatures[7] == 1) {
		this->SelectShape(ParamNames::InertiaMin, selectFeaturesLow[7], selectFeaturesHigh[7]);
	}
	else {
		if (flagCountFeatures[7] == 1) {
			this->CountShape(ParamNames::InertiaMin);
		}
	}
	if (flagFeatures[8] == 1) {
		this->SelectShape(ParamNames::InertiaMax, selectFeaturesLow[8], selectFeaturesHigh[8]);
	}
	else {
		if (flagCountFeatures[8] == 1) {
			this->CountShape(ParamNames::InertiaMax);
		}
	}
	if (flagFeatures[9] == 1) {
		this->SelectShape(ParamNames::Elongation, selectFeaturesLow[9], selectFeaturesHigh[9]);
	}
	else {
		if (flagCountFeatures[9] == 1) {
			this->CountShape(ParamNames::Elongation);
		}
	}
	if (flagFeatures[10] == 1) {
		this->SelectShape(ParamNames::Angle, selectFeaturesLow[10], selectFeaturesHigh[10]);
	}
	else {
		if (flagCountFeatures[10] == 1) {
			this->CountShape(ParamNames::Angle);
		}
	}
	if (flagFeatures[11] == 1) {
		this->SelectShape(ParamNames::ACircularity, selectFeaturesLow[11], selectFeaturesHigh[11]);
	}
	else {
		if (flagCountFeatures[11] == 1) {
			this->CountShape(ParamNames::ACircularity);
		}
	}
	if (flagFeatures[12] == 1) {
		this->SelectShape(ParamNames::ACircularityRMS, selectFeaturesLow[12], selectFeaturesHigh[12]);
	}
	else {
		if (flagCountFeatures[12] == 1) {
			this->CountShape(ParamNames::ACircularityRMS);
		}
	}
	if (flagFeatures[13] == 1) {
		this->SelectShape(ParamNames::ImageBoundCenterX, selectFeaturesLow[13], selectFeaturesHigh[13]);
	}
	else {
		if (flagCountFeatures[13] == 1) {
			this->CountShape(ParamNames::ImageBoundCenterX);
		}
	}
	if (flagFeatures[14] == 1) {
		this->SelectShape(ParamNames::ImageBoundCenterY, selectFeaturesLow[14], selectFeaturesHigh[14]);
	}
	else {
		if (flagCountFeatures[14] == 1) {
			this->CountShape(ParamNames::ImageBoundCenterY);
		}
	}
	if (flagFeatures[15] == 1) {
		this->SelectShape(ParamNames::ImageBoundMinX, selectFeaturesLow[15], selectFeaturesHigh[15]);
	}
	else {
		if (flagCountFeatures[15] == 1) {
			this->CountShape(ParamNames::ImageBoundMinX);
		}
	}
	if (flagFeatures[16] == 1) {
		this->SelectShape(ParamNames::ImageBoundMaxX, selectFeaturesLow[16], selectFeaturesHigh[16]);
	}
	else {
		if (flagCountFeatures[16] == 1) {
			this->CountShape(ParamNames::ImageBoundMaxX);
		}
	}
	if (flagFeatures[17] == 1) {
		this->SelectShape(ParamNames::ImageBoundMinY, selectFeaturesLow[17], selectFeaturesHigh[17]);
	}
	else {
		if (flagCountFeatures[17] == 1) {
			this->CountShape(ParamNames::ImageBoundMinY);
		}
	}
	if (flagFeatures[18] == 1) {
		this->SelectShape(ParamNames::ImageBoundMaxY, selectFeaturesLow[18], selectFeaturesHigh[18]);
	}
	else {
		if (flagCountFeatures[18] == 1) {
			this->CountShape(ParamNames::ImageBoundMaxY);
		}
	}
	if (flagFeatures[19] == 1) {
		this->SelectShape(ParamNames::ImageBoundWidth, selectFeaturesLow[19], selectFeaturesHigh[19]);
	}
	else {
		if (flagCountFeatures[19] == 1) {
			this->CountShape(ParamNames::ImageBoundWidth);
		}
	}
	if (flagFeatures[20] == 1) {
		this->SelectShape(ParamNames::ImageBoundHeight, selectFeaturesLow[20], selectFeaturesHigh[20]);
	}
	else {
		if (flagCountFeatures[20] == 1) {
			this->CountShape(ParamNames::ImageBoundHeight);
		}
	}
	if (flagFeatures[21] == 1) {
		this->SelectShape(ParamNames::ImageBoundAspect, selectFeaturesLow[21], selectFeaturesHigh[21]);
	}
	else {
		if (flagCountFeatures[21] == 1) {
			this->CountShape(ParamNames::ImageBoundAspect);
		}
	}
	if (flagFeatures[22] == 1) {
		this->SelectShape(ParamNames::BoundCenterX, selectFeaturesLow[22], selectFeaturesHigh[22]);
	}
	else {
		if (flagCountFeatures[22] == 1) {
			this->CountShape(ParamNames::BoundCenterX);
		}
	}
	if (flagFeatures[23] == 1) {
		this->SelectShape(ParamNames::BoundCenterY, selectFeaturesLow[23], selectFeaturesHigh[23]);
	}
	else {
		if (flagCountFeatures[23] == 1) {
			this->CountShape(ParamNames::BoundCenterY);
		}
	}
	if (flagFeatures[24] == 1) {
		this->SelectShape(ParamNames::BoundWidth, selectFeaturesLow[24], selectFeaturesHigh[24]);
	}
	else {
		if (flagCountFeatures[24] == 1) {
			this->CountShape(ParamNames::BoundWidth);
		}
	}
	if (flagFeatures[25] == 1) {
		this->SelectShape(ParamNames::BoundHeight, selectFeaturesLow[25], selectFeaturesHigh[25]);
	}
	else {
		if (flagCountFeatures[25] == 1) {
			this->CountShape(ParamNames::BoundHeight);
		}
	}
	if (flagFeatures[26] == 1) {
		this->SelectShape(ParamNames::BoundAspect, selectFeaturesLow[26], selectFeaturesHigh[26]);
	}
	else {
		if (flagCountFeatures[26] == 1) {
			this->CountShape(ParamNames::BoundAspect);
		}
	}
	if (flagFeatures[27] == 1) {
		//lowvalue大于0：1 
		//lowvalue小于0:0
		this->SelectShape(ParamNames::ConnectivityLabel, selectFeaturesLow[27] > 0);
	}
	else {
		if (flagCountFeatures[27] == 1) {
			this->CountShape(ParamNames::ConnectivityLabel);
		}
	}

	this->ProcessingTime = ((double)getTickCount() - start0) / getTickFrequency() * 1000;
	return true;
}













double InsBlob::getProcessingTime() {
	return this->ProcessingTime;
}