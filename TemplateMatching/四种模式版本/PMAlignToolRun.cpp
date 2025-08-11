#include"pch.h"
#include"PMAlignTool.h"






void PMAlignTool::setparameters_run(PMAlignToolParameters_run params) {
	//runparameters
	if (0) {
		this->AngleStart_run = -(params.AngleStart_run+ params.AngleExtent_run);
		this->AngleExtent_run = params.AngleExtent_run;
		this->ScaleMin_run = params.ScaleMin_run;
		this->ScaleMax_run = params.ScaleMax_run;
		this->MinScore_run = params.MinScore_run;
		this->NumMatches_run = params.NumMatches_run;
		this->MaxOverlap_run = params.MaxOverlap_run;
		this->SubPixel_run = params.SubPixel_run;
		this->NumLevels_run = params.NumLevels_run;
		this->Greediness_run = params.Greediness_run;
		//
		this->ScaleCMin_run = params.ScaleCMin_run;
		this->ScaleCMax_run = params.ScaleCMax_run;
		//
		this->AngleStep_run = RAD2DEG(params.AngleStep_run);
		this->ScaleStep_run = params.ScaleStep_run;
		this->ScaleCStep_run = params.ScaleCStep_run;
	}
	else {
		this->AngleStart_run =-(RAD2DEG(params.AngleStart_run)+ RAD2DEG(params.AngleExtent_run));
		this->AngleExtent_run = RAD2DEG(params.AngleExtent_run);
		this->ScaleMin_run = params.ScaleMin_run;
		this->ScaleMax_run = params.ScaleMax_run;
		this->MinScore_run = params.MinScore_run;
		this->NumMatches_run = params.NumMatches_run;
		this->MaxOverlap_run = params.MaxOverlap_run;
		this->SubPixel_run = params.SubPixel_run;
		this->NumLevels_run = params.NumLevels_run;
		this->Greediness_run = params.Greediness_run;
		//zhangyuantest
		//this->Greediness_run = 0.9999;
		//
		this->ScaleCMin_run = params.ScaleCMin_run;
		this->ScaleCMax_run = params.ScaleCMax_run;
		//
		this->AngleStep_run = RAD2DEG(params.AngleStep_run);
		this->ScaleStep_run = params.ScaleStep_run;
		this->ScaleCStep_run = params.ScaleCStep_run;
	}

}


//patquick：sampletime90ms

int PMAlignTool::Find_Scaled_Shape_Model_quick(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
{

	vector<float> times_zhangyuan_;

	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;


	//////zhangyuantest
	start = static_cast<double>(cv::getTickCount());





	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
	//
	HBitmap* Src = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat srcmat, srcmat_cut;
	if (this->flagMask == 0) {
		//
		//Src = Src1;
		//
		Src->Height = Src1->Height;
		Src->Width = Src1->Width;
		Src->Stride = Src1->Stride;
		Src->Data = Src1->Data;
	}
	else {
		//
		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;
		//
		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		//
		for (int r = 0; r < heightcut; r++) {
			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
			}
			for (; c < widthcut; c++) {
				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
			}
		}
		//
		Src->Height = heightcut;
		Src->Width = widthcut;
		Src->Stride = srcmat_cut.step;
		Src->Data = srcmat_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = srcmat_cut.step;
		Mask->Data = this->ImageMaskCut.data;
	}
	//
	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_train;


	//【1】整理参数
	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	//
	Shape_Model NM = *(Shape_Model *)this->ModelID;
	//
	if (Src->Width < TM_Min(NM.Width*this->ScaleMin_run, NM.Height*this->ScaleMin_run)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width*this->ScaleMin_run, NM.Height*this->ScaleMin_run)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
	//【1203zhangyuantest】


	if (this->AngleExtent_run < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMax_run < this->ScaleMin_run) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;




	//【处理角度步长】
	vector<float> AngleStarts_levels(NumLevelsOut, this->AngleStart_run);
	vector<float> AngleExtents_levels(NumLevelsOut, this->AngleExtent_run);
	vector<float> AngleSteps_levels;
	if (this->AngleStep_run < Accurateness) {
		//角度步长需要自动计算
		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		AngleSteps_levels = this->AngleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levels[Y]);
		}
	}
	else {
		//角度步长不需要自动计算
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float AngleSteps_levelsY = this->AngleStep_run*pow(2, Y);
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levelsY);
			AngleSteps_levels.push_back(AngleSteps_levelsY);
		}
	}


	//【处理缩放步长】
	vector<float> ScaleMins_levels(NumLevelsOut, this->ScaleMin_run);
	vector<float> ScaleMaxs_levels(NumLevelsOut, this->ScaleMax_run);
	vector<float> ScaleSteps_levels = this->ScaleSteps_auto;
	if (this->ScaleStep_run < Accurateness) {
		//缩放步长需要自动计算
		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
			this->ScaleStep_run = this->ScaleStep_auto;    ///5
		}
		else {
			this->ScaleStep_run = 0;
		}
		//
		if (this->ScaleStep_run > Accurateness) {
			TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		}
		//
		ScaleSteps_levels = this->ScaleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			if (abs(this->ScaleMax_run - this->ScaleMin_run) < Accurateness) {
				ScaleSteps_levels[Y] = 0;
			}
			if (ScaleSteps_levels[Y] > Accurateness) {
				TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levels[Y]);
			}
		}
	}
	else {
		//缩放步长不需要自动计算
		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float ScaleSteps_levelsY = this->ScaleStep_run*pow(2, Y);
			TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levelsY);
			ScaleSteps_levels.push_back(ScaleSteps_levelsY);
		}
	}

	//zhangyuandebug
	vector<vector<float>> angleslevel_pass(NumLevelsOut);
	vector<vector<float>> scaleslevel_pass(NumLevelsOut);
	//
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		int AngleAmount = (int)(AngleExtents_levels[Y] / AngleSteps_levels[Y]) + 1;						//	要不要+1呢
		int ScaleRAmount = (int)((ScaleMaxs_levels[Y] - ScaleMins_levels[Y]) / ScaleSteps_levels[Y]) + 1;
		if (ScaleSteps_levels[Y] < Accurateness) {
			ScaleRAmount = 1;
		}
		//
		NM.Node[Y].AngleAmount = AngleAmount;
		NM.Node[Y].ScaleRAmount = ScaleRAmount;
		//
		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
		NM.Node[Y].ScaleC = NULL;
		//
		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
		//
		for (int X = 0; X < AngleAmount; X++) {
			NM.Node[Y].Angle[X] = AngleStarts_levels[Y] + X * AngleSteps_levels[Y];				//	最顶层的角度，按AngleStep进行量化
			////zhangyuantest
			angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
		}
		for (int X = 0; X < ScaleRAmount; X++) {
			NM.Node[Y].ScaleR[X] = ScaleMins_levels[Y] + X * ScaleSteps_levels[Y];				//	最顶层的缩放值，按照ScaleRStep进行缩放
			////zhangyuantest
			scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
		}
		//
		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
		if (NM.Node[Y].NSRT == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
	}



	int Status = TM_STATUS_OK;
	//
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//zhangyuantest
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//

	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ((PyramidS == NULL) || (PyramidSMask == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}



	//20241204zhangyuantest
	//	最底层的角度的搜索对应的索引范围（量化）
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		SearchAngleIndex[Y].Start = 0;
		SearchAngleIndex[Y].End = NM.Node[Y].AngleAmount - 1;
		SearchScaleRIndex[Y].Start = 0;
		SearchScaleRIndex[Y].End = NM.Node[Y].ScaleRAmount - 1;
	}



	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time0);



	//【2】在合适的最顶层金字塔做粗匹配
	//【2.1】创建金字塔
	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
		//zhangyuantest
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
	}
	//
	if (Status != TM_STATUS_OK) {
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	//【2.2】找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	//
	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
	{
		int countnumsAngle = (SearchAngleIndex[Z].End - SearchAngleIndex[Z].Start + 1);
		int countnumsScaleR = (SearchScaleRIndex[Z].End - SearchScaleRIndex[Z].Start + 1);
		//
		if (Flag != 0)	break;
		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
		{
			int Index = Y * NM.Node[Z].ScaleRAmount;
			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
			{
				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
				if (countnumsAngle*countnumsScaleR >= 25) {
					if ((ValidW_T > 0) && (ValidH_T > 0))			// && (NM.Contours[Z].PointAmount > 40)	 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
				else {
					//200
					if ((ValidW_T > 0) && (ValidH_T > 0) && (NM.Contours[Z].PointAmount > 50 || NM.Contours[Z].PointAmount >= NM.Contours[0].PointAmount))				 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
			}
		}
		if (StartLevel != -1)	break;
	}
	if (StartLevel == -1) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}

		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}

	//
	/////zhangyuantest
	//StartLevel = 4;

	//


	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			NumMatchesResult = 0;
			//
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}

			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			this->isrunning = 0;
			return Status;
		}
		//
		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
		{
			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
			{
				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				else {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				if (Status != TM_STATUS_OK) {
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;

				}
				//	填充对应位置的一些辅助数据，以方便后续使用 + 
				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
				Pos++;
			}
		}
	}


	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	//
	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
	{
		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + X];
			else
				RT = NSRT[Pos++];
			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
		}
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息

	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}





	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);


	}
	//////////////zhangyuantest
	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);



	//【2.6】 计算顶层金字塔所有满足要求的匹配点
	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.9f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
	{
		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + XX];
			else
				RT = NSRT[Pos++];
			int ValidW_T = SrcW_T - RT.Width + 1;
			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
			{
				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里

				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里


				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)			std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				int CadidateAmountT = 0;
				for (int Y = 0; Y < ValidH_T; Y++)
				{
					int Index = Y * ValidW_T;
					for (int X = 0; X < ValidW_T; X++)
					{
						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
						{
							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
							CadidateT[CadidateAmountT].Col = (float)X;
							CadidateT[CadidateAmountT].Row = (float)Y;
							CadidateAmountT++;
						}
					}
				}
				if (CadidateAmountT > 0)
				{
					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
					{
						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
					}
					//	把本次新增的候选点加入到队列中
					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
					CadidateAmount += CadidateAmountT;
				}
			}
		}
	}
	//  整理匹配点，保留有效匹配点
	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		//	注意赋值
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	else
	{
		if (StartLevel > 2) {
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;
		}
		else
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[StartLevel].Rect.Right - NM.Contours[StartLevel].Rect.Left + 1;
				int ContoursH = NM.Contours[StartLevel].Rect.Bottom - NM.Contours[StartLevel].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(4, StartLevel + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[StartLevel].NSRT[Cadidate[Y].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[StartLevel].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[StartLevel].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[StartLevel].NSRT[Cadidate[X].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[StartLevel].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[StartLevel].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}
		}
	}




	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time1);




	//【3】
	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	vector<double> timesdebugzy(5, 0);
	vector<vector<double>>timesdebugzy__;
	//
	int Z = StartLevel - 1;
	for (; Z >= NumLevels_Lowest; Z--)				//	递增到金字塔的上一层
	{

		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
		//vector<double> angleslevel__;
		//vector<double> scaleslevel__;
		//for (int A = 0; A < CadidateAmount; A++) {
		//	angleslevel__.push_back(NM.Node[Z + 1].Angle[Cadidate[A].AngleIndex]);
		//	scaleslevel__.push_back(NM.Node[Z + 1].ScaleR[Cadidate[A].ScaleRIndex]);
		//}
		vector<double> timesdebugzy__temp;


		start_ = static_cast<double>(cv::getTickCount());


		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}





			time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
			start_ = static_cast<double>(cv::getTickCount());



			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		timesdebugzy__temp.push_back(time0_);
		start_ = static_cast<double>(cv::getTickCount());



		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
		}
		else {
			//有搜索区域
			//Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}

		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}


		////////////zhangyuantest
		//cv::Mat GradX_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradX_S, PyramidS[Z].Width * 4);
		//cv::Mat GradY_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradY_S, PyramidS[Z].Width * 4);


		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		timesdebugzy__temp.push_back(time1_);
		start_ = static_cast<double>(cv::getTickCount());



		////zhangyuantest
		//cv::Mat tstzhangyuan(PyramidS[Z].Height, PyramidS[Z].Width, CV_8UC1, PyramidS[Z].Data);
		//cv::Mat displaytstzhangyuan;
		//cv::cvtColor(tstzhangyuan, displaytstzhangyuan,cv::COLOR_GRAY2RGB);
		////
		//vector<MatchResult> zhangyuanCadidateorin;
		//////
		//vector<cv::Point> zhangyuantest;
		//vector<cv::Vec2f> zhangyuantest_shape;
		//for (int K = 0; K < CadidateAmount; K++) {
		//	zhangyuanCadidateorin.push_back(Cadidate[K]);
		//	//
		//	int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
		//	Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
		//	int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
		//	int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
		//	Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
		//	int X = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + QR1.Width/2);
		//	int Y = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + QR1.Height / 2);
		//	//
		//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = {  0, 0 ,255};
		//	//
		//	zhangyuantest.emplace_back(X,Y);
		//	zhangyuantest_shape.emplace_back(NM.Node[Z+1].Angle[Cadidate[K].AngleIndex], NM.Node[Z+1].ScaleR[Cadidate[K].ScaleRIndex]);
		//}

		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.95f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float extendsize = 4;
			float Width = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			float Height = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			////X方向为了sse凑4的倍数
			//if (Width <= 2) {
			//	SubX = 2;
			//	AddX = 2;
			//}
			//else if (Width <= 4) {
			//	SubX = 3;
			//	AddX = 4;
			//}
			//else {
			//	SubX = 5;
			//	AddX = 6;
			//}
			////y方向不需要凑4的倍数
			//if (Height <= 2) {
			//	SubY = 2;
			//	AddY = 2;
			//}
			//else if (Height <= 3) {
			//	SubY = 3;
			//	AddY = 3;
			//}
			//else if (Height <= 4) {
			//	SubY = 4;
			//	AddY = 4;
			//}
			//else {
			//	SubY = min((int)ceil(Height), 5);
			//	AddY = min((int)ceil(Height), 5);
			//}
			//
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + 0.4999999f + QR1.Left - SubX);       // 
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + 0.4999999f + QR1.Left + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + 0.4999999f + QR1.Top - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + 0.4999999f + QR1.Top + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			Shape_RotatedTemplate RT_zyselect;
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		timesdebugzy__temp.push_back(time2_);
		start_ = static_cast<double>(cv::getTickCount());





		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[Z].Rect.Right - NM.Contours[Z].Rect.Left + 1;
				int ContoursH = NM.Contours[Z].Rect.Bottom - NM.Contours[Z].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(2, Z)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[Z].NSRT[Cadidate[Y].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[Z].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[Z].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[Z].NSRT[Cadidate[X].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[Z].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[Z].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}

		}



		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		timesdebugzy__temp.push_back(time3_);
		start_ = static_cast<double>(cv::getTickCount());



		timesdebugzy__.push_back(timesdebugzy__temp);
	}




	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time2);





	////zhangyuantest
	//cv::Mat tstzhangyuan(PyramidS[this->NumLevels_Lowest].Height, PyramidS[this->NumLevels_Lowest].Width, CV_8UC1, PyramidS[this->NumLevels_Lowest].Data);
	//cv::Mat displaytstzhangyuan;
	//cv::cvtColor(tstzhangyuan, displaytstzhangyuan, cv::COLOR_GRAY2RGB);
	//for (int K = 0; K < CadidateAmount; K++) {
	//	//
	//	float Row = Cadidate[K].Row;											//	输出为适当的形式
	//	float Column = Cadidate[K].Col;
	//	float Angle = NM.Node[this->NumLevels_Lowest].Angle[Cadidate[K].AngleIndex];
	//	float Scale = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[K].ScaleRIndex];
	//	//
	//	if (Scale < this->ScaleMin_run) {
	//		Scale = this->ScaleMin_run;
	//	}
	//	if (Scale > this->ScaleMax_run) {
	//		Scale = this->ScaleMax_run;
	//	}
	//	//
	//	float SinValue = TM_AbsF(sinf(Angle / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Node[NumLevels_Lowest].Height + CosValue * NM.Node[NumLevels_Lowest].Width) * Scale;
	//	float Height = (SinValue * NM.Node[NumLevels_Lowest].Width + CosValue * NM.Node[NumLevels_Lowest].Height) * Scale;
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_Lowest].ScaleRAmount + Cadidate[K].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	float Y = Row - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	float X = Column - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = { 0, 0 ,255 };
	//}









	//【4】处理完成后再按照重叠程度进行一次非极大值抑制
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转和缩放模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[this->NumLevels_Lowest].Rect.Right - NM.Contours[this->NumLevels_Lowest].Rect.Left + 1;
		int ContoursH = NM.Contours[this->NumLevels_Lowest].Rect.Bottom - NM.Contours[this->NumLevels_Lowest].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		//
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			if (ValidAmountT >= NumMatchesResult) {
				break;
			}
			//
			bool Flag = true;
			PointF Center1;
			Shape_RotatedTemplate RT0 = NM.Node[this->NumLevels_Lowest].NSRT[Cadidate[Y].AngleIndex * NM.Node[this->NumLevels_Lowest].ScaleRAmount + Cadidate[Y].ScaleRIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[this->NumLevels_Lowest].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float Scale1 = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[Y].ScaleRIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[this->NumLevels_Lowest].NSRT[Cadidate[X].AngleIndex * NM.Node[this->NumLevels_Lowest].ScaleRAmount + Cadidate[X].ScaleRIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[this->NumLevels_Lowest].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float Scale2 = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[X].ScaleRIndex];
				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);

				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
				if (OverlapArea > UnionArea * this->MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmountT++] = Cadidate[Y];
			}
		}
		CadidateAmount = ValidAmountT;
	}







	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time3);






	//////////////zhangyuantest
	for (; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
		vector<double> timesdebugzy__temp;
		start_ = static_cast<double>(cv::getTickCount());



		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}






			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		timesdebugzy__temp.push_back(time0_);
		start_ = static_cast<double>(cv::getTickCount());


		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}

		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}



		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		timesdebugzy__temp.push_back(time1_);
		start_ = static_cast<double>(cv::getTickCount());



		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.95f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			vector<MatchResult> resultszhangyuan;
			vector<cv::Vec2f> resultszhangyuan_shape;

			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float extendsize = 4;
			float Width = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			float Height = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			////X方向为了sse凑4的倍数
			//if (Width <= 2) {
			//	SubX = 2;
			//	AddX = 2;
			//}
			//else if (Width <= 4) {
			//	SubX = 3;
			//	AddX = 4;
			//}
			//else {
			//	SubX = 5;
			//	AddX = 6;
			//}
			////y方向不需要凑4的倍数
			//if (Height <= 2) {
			//	SubY = 2;
			//	AddY = 2;
			//}
			//else if (Height <= 3) {
			//	SubY = 3;
			//	AddY = 3;
			//}
			//else if (Height <= 4) {
			//	SubY = 4;
			//	AddY = 4;
			//}
			//else {
			//	SubY = min((int)ceil(Height), 5);
			//	AddY = min((int)ceil(Height), 5);
			//}




			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			Shape_RotatedTemplate RT_zyselect;
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						float scoreorin = MR.Score;
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;

			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		timesdebugzy__temp.push_back(time2_);
		start_ = static_cast<double>(cv::getTickCount());



		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		//else
		//{
		//	//
		//	int ValidAmountT = 1;							//	第一个肯定是可以的
		//	qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	for (int Y = 1; Y < CadidateAmount; Y++)
		//	{
		//		bool Flag = true;
		//		for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
		//		{
		//			if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
		//			{
		//				if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
		//				{
		//					Flag = false;	//	找到了相同的数据了，可以退出了
		//					break;
		//				}
		//			}
		//		}
		//		if (Flag == true)
		//		{
		//			Cadidate[ValidAmountT++] = Cadidate[Y];
		//		}
		//	}
		//	CadidateAmount = ValidAmountT;
		//}





		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		timesdebugzy__temp.push_back(time3_);
		start_ = static_cast<double>(cv::getTickCount());



		timesdebugzy__.push_back(timesdebugzy__temp);
	}








	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time4);






	int NumLevels_result = 0;



	//【5】整理匹配结果（NumLevels_Lowest层，像素级别）
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[NumLevels_result].Angle[Cadidate[Y].AngleIndex];
		Scale[Y] = NM.Node[NumLevels_result].ScaleR[Cadidate[Y].ScaleRIndex];
		//
		if (Scale[Y] < this->ScaleMin_run) {
			Scale[Y] = this->ScaleMin_run;
		}
		if (Scale[Y] > this->ScaleMax_run) {
			Scale[Y] = this->ScaleMax_run;
		}
	}




	//【6】亚像素处理
	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
	{

		if (NM.Pregeneration == 0)
		{
			//【预处理】
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) {
				std::free(NSRT_List);
				NSRT_List = NULL;
			}
			//【所有可能用到的模版索引】
			NSRT_List = (int *)malloc(NM.Node[NumLevels_result].AngleAmount * NM.Node[NumLevels_result].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			memset(NSRT_List, 255, NM.Node[NumLevels_result].AngleAmount * NM.Node[NumLevels_result].ScaleRAmount * sizeof(int));
			//
			NSRT_Amount = 0;
			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
				int AngleIndex = Cadidate[Y].AngleIndex;
				int ScaleRIndex = Cadidate[Y].ScaleRIndex;

				//zhangyuantest
				for (int X = -1; X <= 1; X++)
				{
					int AngleIndexnow = AngleIndex + X;
					if ((AngleIndexnow < SearchAngleIndex[0].Start) || (AngleIndexnow > SearchAngleIndex[0].End)) {
						continue;
					}
					for (int Y = -1; Y <= 1; Y++) {
						int ScaleRIndexnow = ScaleRIndex + Y;
						if ((ScaleRIndexnow < SearchScaleRIndex[0].Start) || (ScaleRIndexnow > SearchScaleRIndex[0].End)) {
							continue;
						}
						else {
							NSRT_List[AngleIndexnow * NM.Node[NumLevels_result].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			//【所有可能用到的旋转缩放后的模版】
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[NumLevels_result].AngleAmount; J++)
			{
				int Index = J * NM.Node[NumLevels_result].ScaleRAmount;
				for (int I = 0; I < NM.Node[NumLevels_result].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						//zhangyuantest
						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[NumLevels_result], NM.Node[NumLevels_result].Angle[J], NM.Node[NumLevels_result].ScaleR[I], NM.Node[NumLevels_result].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);

						/*if (NM.Node[0].ScaleR[I] > 1.0f)
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						else
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)			std::free(TempScore);
							if (Cadidate != NULL)			std::free(Cadidate);
							if (CadidateT != NULL)			std::free(CadidateT);
							if (GradX_S != NULL)			std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
						NM.Node[NumLevels_result].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[NumLevels_result].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[NumLevels_result].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[NumLevels_result].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;

			int ScaleRIndex = Cadidate[Y].ScaleRIndex;


			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
				}
				else
				{
					RT = NM.Node[NumLevels_result].NSRT[Cadidate[Y].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[Y].ScaleRIndex];
				}
				float Value[9];
				//zhangyuantest:sse加速测试
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
				//
				//
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}







	///zhangyuantest：微调在原始图上的位置








	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time5);







	//【7】返回最终匹配结果
	for (int K = 0; K < NumMatchesResult; K++)
	{
		//
		float SinValue = TM_AbsF(sinf(Angle[K] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[K] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Node[NumLevels_result].Height + CosValue * NM.Node[NumLevels_result].Width) * Scale[K];
		float Height = (SinValue * NM.Node[NumLevels_result].Width + CosValue * NM.Node[NumLevels_result].Height) * Scale[K];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[K].ScaleRIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[K] = Row[K] - NM.Node[NumLevels_result].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		Column[K] = Column[K] - NM.Node[NumLevels_result].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
		for (int j = 0; j < NumLevels_result; j++) {
			Row[K] = (Row[K] * 2) + 0.5;  // 映射回上一层
			Column[K] = (Column[K] * 2) + 0.5;
		}
		//
		Row[K] += 0.5;
		Column[K] += 0.5;





		//float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		//float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		////	旋转Angle角度并缩放Scale大小后的尺寸
		//float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
		//float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
		////	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		//int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
		////	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		//Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		//Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
	}







	////zhangyuantest

	//cv::Mat tstzhangyuan(PyramidS[this->NumLevels_Lowest].Height, PyramidS[this->NumLevels_Lowest].Width, CV_8UC1, PyramidS[this->NumLevels_Lowest].Data);
	//cv::Mat displaytstzhangyuan;
	//cv::cvtColor(tstzhangyuan, displaytstzhangyuan, cv::COLOR_GRAY2RGB);
	//for (int K = 0; K < NumMatchesResult; K++) {
	//	float SinValue = TM_AbsF(sinf(Angle[K] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[K] / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Node[NumLevels_Lowest].Height + CosValue * NM.Node[NumLevels_Lowest].Width) * Scale[K];
	//	float Height = (SinValue * NM.Node[NumLevels_Lowest].Width + CosValue * NM.Node[NumLevels_Lowest].Height) * Scale[K];
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_Lowest].ScaleRAmount + Cadidate[K].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	float Y = Row[K] - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	float X = Column[K] - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = { 0, 0 ,255 };
	//}
















	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time5);



	////【7】返回最终匹配结果

	//for (int Y = 0; Y < NumMatchesResult; Y++)
	//{
	//	float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
	//	float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//}


	for (int Y = 0; Y < NumMatchesResult; Y++) {
		Row[Y] += this->offsetMaskCut_y;
		Column[Y] += this->offsetMaskCut_x;

	}







	//释放一些内存
	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
			NM.Node[Y].Angle = NULL;
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
			NM.Node[Y].ScaleR = NULL;
			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
			NM.Node[Y].ScaleC = NULL;
			if (NM.Node[Y].NSRT != NULL)
			{
				std::free(NM.Node[Y].NSRT);
			}
			NM.Node[Y].NSRT = NULL;
		}
		//std::free(NM.Node);
	}


	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//FreeMemory:
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
	delete Src;
	delete Mask;
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		std::free(PyramidS);
	}
	if (PyramidSMask != NULL)
	{
		TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
		std::free(PyramidSMask);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		std::free(NSRT);
	}
	if (NSRT_List != NULL)	std::free(NSRT_List);

	//if (SrcB.Data != NULL) free(SrcB.Data);
	this->isrunning = 0;
	return Status;
}


////quick+max：sampletime180ms

int PMAlignTool::Find_Scaled_Shape_Model_quickmax(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
{

	vector<float> times_zhangyuan_;

	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;


	//////zhangyuantest
	 start = static_cast<double>(cv::getTickCount());





	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
	//
	HBitmap* Src = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat srcmat, srcmat_cut;
	if (this->flagMask == 0) {
		//
		//Src = Src1;
		//
		Src->Height = Src1->Height;
		Src->Width = Src1->Width;
		Src->Stride = Src1->Stride;
		Src->Data = Src1->Data;
	}
	else {
		//
		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;
		//
		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		//
		for (int r = 0; r < heightcut; r++) {
			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
			}
			for (; c < widthcut; c++) {
				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
			}
		}
		//
		Src->Height = heightcut;
		Src->Width = widthcut;
		Src->Stride = srcmat_cut.step;
		Src->Data = srcmat_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = srcmat_cut.step;
		Mask->Data = this->ImageMaskCut.data;
	}
	//
	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_train;


	//【1】整理参数
	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	//
	Shape_Model NM = *(Shape_Model *)this->ModelID;
	//
	if (Src->Width < TM_Min(NM.Width*this->ScaleMin_run, NM.Height*this->ScaleMin_run)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width*this->ScaleMin_run, NM.Height*this->ScaleMin_run)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
	//【1203zhangyuantest】


	if (this->AngleExtent_run < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMax_run < this->ScaleMin_run) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;




	//【处理角度步长】
	vector<float> AngleStarts_levels(NumLevelsOut, this->AngleStart_run);
	vector<float> AngleExtents_levels(NumLevelsOut, this->AngleExtent_run);
	vector<float> AngleSteps_levels;
	if (this->AngleStep_run < Accurateness) {
		//角度步长需要自动计算
		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		AngleSteps_levels = this->AngleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levels[Y]);
		}
	}
	else {
		//角度步长不需要自动计算
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float AngleSteps_levelsY = this->AngleStep_run*pow(2, Y);
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levelsY);
			AngleSteps_levels.push_back(AngleSteps_levelsY);
		}
	}


	//【处理缩放步长】
	vector<float> ScaleMins_levels(NumLevelsOut, this->ScaleMin_run);
	vector<float> ScaleMaxs_levels(NumLevelsOut, this->ScaleMax_run);
	vector<float> ScaleSteps_levels = this->ScaleSteps_auto;
	if (this->ScaleStep_run < Accurateness) {
		//缩放步长需要自动计算
		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
			this->ScaleStep_run = this->ScaleStep_auto;    ///5
		}
		else {
			this->ScaleStep_run = 0;
		}
		//
		if (this->ScaleStep_run > Accurateness) {
			TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		}
		//
		ScaleSteps_levels = this->ScaleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			if (abs(this->ScaleMax_run - this->ScaleMin_run) < Accurateness) {
				ScaleSteps_levels[Y] = 0;
			}
			if (ScaleSteps_levels[Y] > Accurateness) {
				TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levels[Y]);
			}
		}
	}
	else {
		//缩放步长不需要自动计算
		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float ScaleSteps_levelsY = this->ScaleStep_run*pow(2, Y);
			TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levelsY);
			ScaleSteps_levels.push_back(ScaleSteps_levelsY);
		}
	}

	//zhangyuandebug
	vector<vector<float>> angleslevel_pass(NumLevelsOut);
	vector<vector<float>> scaleslevel_pass(NumLevelsOut);
	//
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		int AngleAmount = (int)(AngleExtents_levels[Y] / AngleSteps_levels[Y]) + 1;						//	要不要+1呢
		int ScaleRAmount = (int)((ScaleMaxs_levels[Y] - ScaleMins_levels[Y]) / ScaleSteps_levels[Y]) + 1;
		if (ScaleSteps_levels[Y] < Accurateness) {
			ScaleRAmount = 1;
		}
		//
		NM.Node[Y].AngleAmount = AngleAmount;
		NM.Node[Y].ScaleRAmount = ScaleRAmount;
		//
		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
		NM.Node[Y].ScaleC = NULL;
		//
		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
		//
		for (int X = 0; X < AngleAmount; X++) {
			NM.Node[Y].Angle[X] = AngleStarts_levels[Y] + X * AngleSteps_levels[Y];				//	最顶层的角度，按AngleStep进行量化
			////zhangyuantest
			angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
		}
		for (int X = 0; X < ScaleRAmount; X++) {
			NM.Node[Y].ScaleR[X] = ScaleMins_levels[Y] + X * ScaleSteps_levels[Y];				//	最顶层的缩放值，按照ScaleRStep进行缩放
			////zhangyuantest
			scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
		}
		//
		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
		if (NM.Node[Y].NSRT == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
	}



	int Status = TM_STATUS_OK;
	//
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//zhangyuantest
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//

	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ((PyramidS == NULL) || (PyramidSMask == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}



	//20241204zhangyuantest
	//	最底层的角度的搜索对应的索引范围（量化）
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		SearchAngleIndex[Y].Start = 0;
		SearchAngleIndex[Y].End = NM.Node[Y].AngleAmount - 1;
		SearchScaleRIndex[Y].Start = 0;
		SearchScaleRIndex[Y].End = NM.Node[Y].ScaleRAmount - 1;
	}



	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time0);



	//【2】在合适的最顶层金字塔做粗匹配
	//【2.1】创建金字塔
	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
		//zhangyuantest
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
	}
	//
	if (Status != TM_STATUS_OK) {
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	//【2.2】找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	//
	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
	{
		int countnumsAngle = (SearchAngleIndex[Z].End - SearchAngleIndex[Z].Start + 1);
		int countnumsScaleR = (SearchScaleRIndex[Z].End - SearchScaleRIndex[Z].Start + 1);
		//
		if (Flag != 0)	break;
		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
		{
			int Index = Y * NM.Node[Z].ScaleRAmount;
			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
			{
				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
				if (countnumsAngle*countnumsScaleR >= 25) {
					if ((ValidW_T > 0) && (ValidH_T > 0))			// && (NM.Contours[Z].PointAmount > 40)	 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
				else {
					//200
					if ((ValidW_T > 0) && (ValidH_T > 0) && (NM.Contours[Z].PointAmount > 50 || NM.Contours[Z].PointAmount >= NM.Contours[0].PointAmount))				 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
			}
		}
		if (StartLevel != -1)	break;
	}
	if (StartLevel == -1) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}

		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}

	//
	/////zhangyuantest
	//StartLevel = 4;

	//


	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			NumMatchesResult = 0;
			//
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}

			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			this->isrunning = 0;
			return Status;
		}
		//
		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
		{
			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
			{
				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				else {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				if (Status != TM_STATUS_OK) {
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;

				}
				//	填充对应位置的一些辅助数据，以方便后续使用 + 
				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
				Pos++;
			}
		}
	}


	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	//
	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
	{
		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + X];
			else
				RT = NSRT[Pos++];
			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
		}
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息

	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}





	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);


	}
	//////////////zhangyuantest
	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);



	//【2.6】 计算顶层金字塔所有满足要求的匹配点
	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.9f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
	{
		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + XX];
			else
				RT = NSRT[Pos++];
			int ValidW_T = SrcW_T - RT.Width + 1;
			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
			{
				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里

				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里


				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)			std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				int CadidateAmountT = 0;
				for (int Y = 0; Y < ValidH_T; Y++)
				{
					int Index = Y * ValidW_T;
					for (int X = 0; X < ValidW_T; X++)
					{
						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
						{
							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
							CadidateT[CadidateAmountT].Col = (float)X;
							CadidateT[CadidateAmountT].Row = (float)Y;
							CadidateAmountT++;
						}
					}
				}
				if (CadidateAmountT > 0)
				{
					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
					{
						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
					}
					//	把本次新增的候选点加入到队列中
					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
					CadidateAmount += CadidateAmountT;
				}
			}
		}
	}
	//  整理匹配点，保留有效匹配点
	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;	
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		//	注意赋值
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	else
	{
		if (StartLevel>2) {
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;
		}
		else 
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[StartLevel].Rect.Right - NM.Contours[StartLevel].Rect.Left + 1;
				int ContoursH = NM.Contours[StartLevel].Rect.Bottom - NM.Contours[StartLevel].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(4, StartLevel + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[StartLevel].NSRT[Cadidate[Y].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[StartLevel].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[StartLevel].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[StartLevel].NSRT[Cadidate[X].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[StartLevel].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[StartLevel].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}
		}
	}




	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time1);




	//【3】
	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	vector<double> timesdebugzy(5,0);
	vector<vector<double>>timesdebugzy__;
	//
	int Z = StartLevel - 1;
	for (; Z >= NumLevels_Lowest; Z--)				//	递增到金字塔的上一层
	{

		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
		//vector<double> angleslevel__;
		//vector<double> scaleslevel__;
		//for (int A = 0; A < CadidateAmount; A++) {
		//	angleslevel__.push_back(NM.Node[Z + 1].Angle[Cadidate[A].AngleIndex]);
		//	scaleslevel__.push_back(NM.Node[Z + 1].ScaleR[Cadidate[A].ScaleRIndex]);
		//}
		vector<double> timesdebugzy__temp;


		start_ = static_cast<double>(cv::getTickCount());


		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}





			time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
			start_ = static_cast<double>(cv::getTickCount());



			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		timesdebugzy__temp.push_back(time0_);
		start_ = static_cast<double>(cv::getTickCount());



		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			//Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}

		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}


		////////////zhangyuantest
		//cv::Mat GradX_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradX_S, PyramidS[Z].Width * 4);
		//cv::Mat GradY_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradY_S, PyramidS[Z].Width * 4);


		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		timesdebugzy__temp.push_back(time1_);
		start_ = static_cast<double>(cv::getTickCount());



		////zhangyuantest
		//cv::Mat tstzhangyuan(PyramidS[Z].Height, PyramidS[Z].Width, CV_8UC1, PyramidS[Z].Data);
		//cv::Mat displaytstzhangyuan;
		//cv::cvtColor(tstzhangyuan, displaytstzhangyuan,cv::COLOR_GRAY2RGB);
		////
		//vector<MatchResult> zhangyuanCadidateorin;
		//////
		//vector<cv::Point> zhangyuantest;
		//vector<cv::Vec2f> zhangyuantest_shape;
		//for (int K = 0; K < CadidateAmount; K++) {
		//	zhangyuanCadidateorin.push_back(Cadidate[K]);
		//	//
		//	int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
		//	Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
		//	int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
		//	int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
		//	Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
		//	int X = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + QR1.Width/2);
		//	int Y = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + QR1.Height / 2);
		//	//
		//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = {  0, 0 ,255};
		//	//
		//	zhangyuantest.emplace_back(X,Y);
		//	zhangyuantest_shape.emplace_back(NM.Node[Z+1].Angle[Cadidate[K].AngleIndex], NM.Node[Z+1].ScaleR[Cadidate[K].ScaleRIndex]);
		//}

		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.9f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float extendsize =4;
			float Width = (SinValue * extendsize + CosValue * extendsize) * ScaleNow ;   //*(1.0 / pow(2, Z))
			float Height = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			//X方向为了sse凑4的倍数
			if (Width <= 2) {
				SubX = 2;
				AddX = 2;
			}
			else if (Width <= 4) {
				SubX = 3;
				AddX = 4;
			}
			else {
				SubX = 5;
				AddX = 6;
			}
			//y方向不需要凑4的倍数
			if (Height <= 2) {
				SubY = 2;
				AddY = 2;
			}
			else if (Height <= 3) {
				SubY = 3;
				AddY = 3;
			}
			else if (Height <= 4) {
				SubY = 4;
				AddY = 4;
			}
			else {
				SubY = min((int)ceil(Height), 5);
				AddY = min((int)ceil(Height), 5);
			}
			//
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + 0.4999999f + QR1.Left - SubX);       // 
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + 0.4999999f + QR1.Left + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + 0.4999999f + QR1.Top - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + 0.4999999f + QR1.Top + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			Shape_RotatedTemplate RT_zyselect;
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		timesdebugzy__temp.push_back(time2_);
		start_ = static_cast<double>(cv::getTickCount());





		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[Z].Rect.Right - NM.Contours[Z].Rect.Left + 1;
				int ContoursH = NM.Contours[Z].Rect.Bottom - NM.Contours[Z].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(2, Z + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[Z].NSRT[Cadidate[Y].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[Z].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[Z].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[Z].NSRT[Cadidate[X].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[Z].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[Z].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}

		}



		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		timesdebugzy__temp.push_back(time3_);
		start_ = static_cast<double>(cv::getTickCount());



		timesdebugzy__.push_back(timesdebugzy__temp);
	}




	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time2);





	////zhangyuantest
	//cv::Mat tstzhangyuan(PyramidS[this->NumLevels_Lowest].Height, PyramidS[this->NumLevels_Lowest].Width, CV_8UC1, PyramidS[this->NumLevels_Lowest].Data);
	//cv::Mat displaytstzhangyuan;
	//cv::cvtColor(tstzhangyuan, displaytstzhangyuan, cv::COLOR_GRAY2RGB);
	//for (int K = 0; K < CadidateAmount; K++) {
	//	//
	//	float Row = Cadidate[K].Row;											//	输出为适当的形式
	//	float Column = Cadidate[K].Col;
	//	float Angle = NM.Node[this->NumLevels_Lowest].Angle[Cadidate[K].AngleIndex];
	//	float Scale = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[K].ScaleRIndex];
	//	//
	//	if (Scale < this->ScaleMin_run) {
	//		Scale = this->ScaleMin_run;
	//	}
	//	if (Scale > this->ScaleMax_run) {
	//		Scale = this->ScaleMax_run;
	//	}
	//	//
	//	float SinValue = TM_AbsF(sinf(Angle / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Node[NumLevels_Lowest].Height + CosValue * NM.Node[NumLevels_Lowest].Width) * Scale;
	//	float Height = (SinValue * NM.Node[NumLevels_Lowest].Width + CosValue * NM.Node[NumLevels_Lowest].Height) * Scale;
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_Lowest].ScaleRAmount + Cadidate[K].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	float Y = Row - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	float X = Column - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = { 0, 0 ,255 };
	//}









	//【4】处理完成后再按照重叠程度进行一次非极大值抑制
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转和缩放模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[this->NumLevels_Lowest].Rect.Right - NM.Contours[this->NumLevels_Lowest].Rect.Left + 1;
		int ContoursH = NM.Contours[this->NumLevels_Lowest].Rect.Bottom - NM.Contours[this->NumLevels_Lowest].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		//
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			if (ValidAmountT >= NumMatchesResult) {
				break;
			}
			//
			bool Flag = true;
			PointF Center1;
			Shape_RotatedTemplate RT0 = NM.Node[this->NumLevels_Lowest].NSRT[Cadidate[Y].AngleIndex * NM.Node[this->NumLevels_Lowest].ScaleRAmount + Cadidate[Y].ScaleRIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[this->NumLevels_Lowest].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float Scale1 = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[Y].ScaleRIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[this->NumLevels_Lowest].NSRT[Cadidate[X].AngleIndex * NM.Node[this->NumLevels_Lowest].ScaleRAmount + Cadidate[X].ScaleRIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[this->NumLevels_Lowest].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float Scale2 = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[X].ScaleRIndex];
				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
	
				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
				if (OverlapArea > UnionArea * this->MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmountT++] = Cadidate[Y];
			}
		}
		CadidateAmount = ValidAmountT;
	}









	//////////////zhangyuantest
	for (; Z >=0; Z--)				//	递增到金字塔的上一层
	{
		vector<double> timesdebugzy__temp;
		start_ = static_cast<double>(cv::getTickCount());



		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}






			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		timesdebugzy__temp.push_back(time0_);
		start_ = static_cast<double>(cv::getTickCount());


		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}

		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}



		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		timesdebugzy__temp.push_back(time1_);
		start_ = static_cast<double>(cv::getTickCount());



		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.9f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			vector<MatchResult> resultszhangyuan;
			vector<cv::Vec2f> resultszhangyuan_shape;

			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float extendsize = 4;
			float Width = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			float Height = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			////X方向为了sse凑4的倍数
			//if (Width <= 2) {
			//	SubX = 2;
			//	AddX = 2;
			//}
			//else if (Width <= 4) {
			//	SubX = 3;
			//	AddX = 4;
			//}
			//else {
			//	SubX = 5;
			//	AddX = 6;
			//}
			////y方向不需要凑4的倍数
			//if (Height <= 2) {
			//	SubY = 2;
			//	AddY = 2;
			//}
			//else if (Height <= 3) {
			//	SubY = 3;
			//	AddY = 3;
			//}
			//else if (Height <= 4) {
			//	SubY = 4;
			//	AddY = 4;
			//}
			//else {
			//	SubY = min((int)ceil(Height), 5);
			//	AddY = min((int)ceil(Height), 5);
			//}




			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 2, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			Shape_RotatedTemplate RT_zyselect;
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						float scoreorin = MR.Score;
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;

			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		timesdebugzy__temp.push_back(time2_);
		start_ = static_cast<double>(cv::getTickCount());



		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			//
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;


		}





		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		timesdebugzy__temp.push_back(time3_);
		start_ = static_cast<double>(cv::getTickCount());



		timesdebugzy__.push_back(timesdebugzy__temp);
	}








	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time3);






	int NumLevels_result = 0;



	//【5】整理匹配结果（NumLevels_Lowest层，像素级别）
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[NumLevels_result].Angle[Cadidate[Y].AngleIndex];
		Scale[Y] = NM.Node[NumLevels_result].ScaleR[Cadidate[Y].ScaleRIndex];
		//
		if (Scale[Y] < this->ScaleMin_run) {
			Scale[Y] = this->ScaleMin_run;
		}
		if (Scale[Y] > this->ScaleMax_run) {
			Scale[Y] = this->ScaleMax_run;
		}
	}




	//【6】亚像素处理
	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
	{

		if (NM.Pregeneration == 0)
		{
			//【预处理】
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) {
				std::free(NSRT_List);
				NSRT_List = NULL;
			}
			//【所有可能用到的模版索引】
			NSRT_List = (int *)malloc(NM.Node[NumLevels_result].AngleAmount * NM.Node[NumLevels_result].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			memset(NSRT_List, 255, NM.Node[NumLevels_result].AngleAmount * NM.Node[NumLevels_result].ScaleRAmount * sizeof(int));
			//
			NSRT_Amount = 0;
			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
				int AngleIndex = Cadidate[Y].AngleIndex;
				int ScaleRIndex = Cadidate[Y].ScaleRIndex;

				//zhangyuantest
				for (int X = -1; X <= 1; X++)
				{
					int AngleIndexnow = AngleIndex + X;
					if ((AngleIndexnow < SearchAngleIndex[0].Start) || (AngleIndexnow > SearchAngleIndex[0].End)) {
						continue;
					}
					for (int Y = -1; Y <= 1; Y++) {
						int ScaleRIndexnow = ScaleRIndex + Y;
						if ((ScaleRIndexnow < SearchScaleRIndex[0].Start) || (ScaleRIndexnow > SearchScaleRIndex[0].End)) {
							continue;
						}
						else {
							NSRT_List[AngleIndexnow * NM.Node[NumLevels_result].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			//【所有可能用到的旋转缩放后的模版】
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[NumLevels_result].AngleAmount; J++)
			{
				int Index = J * NM.Node[NumLevels_result].ScaleRAmount;
				for (int I = 0; I < NM.Node[NumLevels_result].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						//zhangyuantest
						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[NumLevels_result], NM.Node[NumLevels_result].Angle[J], NM.Node[NumLevels_result].ScaleR[I], NM.Node[NumLevels_result].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);

						/*if (NM.Node[0].ScaleR[I] > 1.0f)
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						else
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)			std::free(TempScore);
							if (Cadidate != NULL)			std::free(Cadidate);
							if (CadidateT != NULL)			std::free(CadidateT);
							if (GradX_S != NULL)			std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
						NM.Node[NumLevels_result].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[NumLevels_result].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[NumLevels_result].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[NumLevels_result].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;

			int ScaleRIndex = Cadidate[Y].ScaleRIndex;


			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
				}
				else
				{
					RT = NM.Node[NumLevels_result].NSRT[Cadidate[Y].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[Y].ScaleRIndex];
				}
				float Value[9];
				//zhangyuantest:sse加速测试
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
				//
				//
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}







	///zhangyuantest：微调在原始图上的位置








	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time4);







	//【7】返回最终匹配结果
	for (int K = 0; K< NumMatchesResult; K++)
	{
		//
		float SinValue = TM_AbsF(sinf(Angle[K] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[K] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Node[NumLevels_result].Height + CosValue * NM.Node[NumLevels_result].Width) * Scale[K];
		float Height = (SinValue * NM.Node[NumLevels_result].Width + CosValue * NM.Node[NumLevels_result].Height) * Scale[K];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[K].ScaleRIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[K] = Row[K] - NM.Node[NumLevels_result].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		Column[K] = Column[K] - NM.Node[NumLevels_result].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
		for (int j = 0; j < NumLevels_result; j++) {
			Row[K] = (Row[K] * 2) + 0.5;  // 映射回上一层
			Column[K] = (Column[K] * 2) + 0.5;
		}
		//
		Row[K] += 0.5;
		Column[K] += 0.5;





		//float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		//float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		////	旋转Angle角度并缩放Scale大小后的尺寸
		//float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
		//float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
		////	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		//int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
		////	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		//Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		//Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
	}







	////zhangyuantest

	//cv::Mat tstzhangyuan(PyramidS[this->NumLevels_Lowest].Height, PyramidS[this->NumLevels_Lowest].Width, CV_8UC1, PyramidS[this->NumLevels_Lowest].Data);
	//cv::Mat displaytstzhangyuan;
	//cv::cvtColor(tstzhangyuan, displaytstzhangyuan, cv::COLOR_GRAY2RGB);
	//for (int K = 0; K < NumMatchesResult; K++) {
	//	float SinValue = TM_AbsF(sinf(Angle[K] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[K] / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Node[NumLevels_Lowest].Height + CosValue * NM.Node[NumLevels_Lowest].Width) * Scale[K];
	//	float Height = (SinValue * NM.Node[NumLevels_Lowest].Width + CosValue * NM.Node[NumLevels_Lowest].Height) * Scale[K];
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_Lowest].ScaleRAmount + Cadidate[K].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	float Y = Row[K] - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	float X = Column[K] - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = { 0, 0 ,255 };
	//}
















	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time5);



	////【7】返回最终匹配结果

	//for (int Y = 0; Y < NumMatchesResult; Y++)
	//{
	//	float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
	//	float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//}


	for (int Y = 0; Y < NumMatchesResult; Y++) {
		Row[Y] += this->offsetMaskCut_y;
		Column[Y] += this->offsetMaskCut_x;

	}







	//释放一些内存
	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
			NM.Node[Y].Angle = NULL;
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
			NM.Node[Y].ScaleR = NULL;
			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
			NM.Node[Y].ScaleC = NULL;
			if (NM.Node[Y].NSRT != NULL)
			{
				std::free(NM.Node[Y].NSRT);
			}
			NM.Node[Y].NSRT = NULL;
		}
		//std::free(NM.Node);
	}


	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//FreeMemory:
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
	delete Src;
	delete Mask;
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		std::free(PyramidS);
	}
	if (PyramidSMask != NULL)
	{
		TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
		std::free(PyramidSMask);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		std::free(NSRT);
	}
	if (NSRT_List != NULL)	std::free(NSRT_List);

	//if (SrcB.Data != NULL) free(SrcB.Data);
	this->isrunning = 0;
	return Status;
}


////patmax：sampletime350ms，效果==原来

int PMAlignTool::Find_Scaled_Shape_Model_max(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
{

	vector<float> times_zhangyuan_;

	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;


	//////zhangyuantest
	start = static_cast<double>(cv::getTickCount());





	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
	//
	HBitmap* Src = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat srcmat, srcmat_cut;
	if (this->flagMask == 0) {
		//
		//Src = Src1;
		//
		Src->Height = Src1->Height;
		Src->Width = Src1->Width;
		Src->Stride = Src1->Stride;
		Src->Data = Src1->Data;
	}
	else {
		//
		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;
		//
		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		//
		for (int r = 0; r < heightcut; r++) {
			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
			}
			for (; c < widthcut; c++) {
				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
			}
		}
		//
		Src->Height = heightcut;
		Src->Width = widthcut;
		Src->Stride = srcmat_cut.step;
		Src->Data = srcmat_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = srcmat_cut.step;
		Mask->Data = this->ImageMaskCut.data;
	}
	//
	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_train;


	//【1】整理参数
	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	//
	Shape_Model NM = *(Shape_Model *)this->ModelID;
	//
	if (Src->Width < TM_Min(NM.Width*this->ScaleMin_run, NM.Height*this->ScaleMin_run)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width*this->ScaleMin_run, NM.Height*this->ScaleMin_run)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
	//【1203zhangyuantest】


	if (this->AngleExtent_run < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMax_run < this->ScaleMin_run) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;




	//【处理角度步长】
	vector<float> AngleStarts_levels(NumLevelsOut, this->AngleStart_run);
	vector<float> AngleExtents_levels(NumLevelsOut, this->AngleExtent_run);
	vector<float> AngleSteps_levels;
	if (this->AngleStep_run < Accurateness) {
		//角度步长需要自动计算
		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		AngleSteps_levels = this->AngleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levels[Y]);
		}
	}
	else {
		//角度步长不需要自动计算
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float AngleSteps_levelsY = this->AngleStep_run*pow(2, Y);
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levelsY);
			AngleSteps_levels.push_back(AngleSteps_levelsY);
		}
	}


	//【处理缩放步长】
	vector<float> ScaleMins_levels(NumLevelsOut, this->ScaleMin_run);
	vector<float> ScaleMaxs_levels(NumLevelsOut, this->ScaleMax_run);
	vector<float> ScaleSteps_levels = this->ScaleSteps_auto;
	if (this->ScaleStep_run < Accurateness) {
		//缩放步长需要自动计算
		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
			this->ScaleStep_run = this->ScaleStep_auto;    ///5
		}
		else {
			this->ScaleStep_run = 0;
		}
		//
		if (this->ScaleStep_run > Accurateness) {
			TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		}
		//
		ScaleSteps_levels = this->ScaleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			if (abs(this->ScaleMax_run - this->ScaleMin_run) < Accurateness) {
				ScaleSteps_levels[Y] = 0;
			}
			if (ScaleSteps_levels[Y] > Accurateness) {
				TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levels[Y]);
			}
		}
	}
	else {
		//缩放步长不需要自动计算
		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float ScaleSteps_levelsY = this->ScaleStep_run*pow(2, Y);
			TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levelsY);
			ScaleSteps_levels.push_back(ScaleSteps_levelsY);
		}
	}

	//zhangyuandebug
	vector<vector<float>> angleslevel_pass(NumLevelsOut);
	vector<vector<float>> scaleslevel_pass(NumLevelsOut);
	//
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		int AngleAmount = (int)(AngleExtents_levels[Y] / AngleSteps_levels[Y]) + 1;						//	要不要+1呢
		int ScaleRAmount = (int)((ScaleMaxs_levels[Y] - ScaleMins_levels[Y]) / ScaleSteps_levels[Y]) + 1;
		if (ScaleSteps_levels[Y] < Accurateness) {
			ScaleRAmount = 1;
		}
		//
		NM.Node[Y].AngleAmount = AngleAmount;
		NM.Node[Y].ScaleRAmount = ScaleRAmount;
		//
		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
		NM.Node[Y].ScaleC = NULL;
		//
		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
		//
		for (int X = 0; X < AngleAmount; X++) {
			NM.Node[Y].Angle[X] = AngleStarts_levels[Y] + X * AngleSteps_levels[Y];				//	最顶层的角度，按AngleStep进行量化
			////zhangyuantest
			angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
		}
		for (int X = 0; X < ScaleRAmount; X++) {
			NM.Node[Y].ScaleR[X] = ScaleMins_levels[Y] + X * ScaleSteps_levels[Y];				//	最顶层的缩放值，按照ScaleRStep进行缩放
			////zhangyuantest
			scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
		}
		//
		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
		if (NM.Node[Y].NSRT == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
	}



	int Status = TM_STATUS_OK;
	//
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//zhangyuantest
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//

	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ((PyramidS == NULL) || (PyramidSMask == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}



	//20241204zhangyuantest
	//	最底层的角度的搜索对应的索引范围（量化）
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		SearchAngleIndex[Y].Start = 0;
		SearchAngleIndex[Y].End = NM.Node[Y].AngleAmount - 1;
		SearchScaleRIndex[Y].Start = 0;
		SearchScaleRIndex[Y].End = NM.Node[Y].ScaleRAmount - 1;
	}



	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time0);



	//【2】在合适的最顶层金字塔做粗匹配
	//【2.1】创建金字塔
	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
		//zhangyuantest
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
	}
	//
	if (Status != TM_STATUS_OK) {
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	//【2.2】找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	//
	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
	{
		int countnumsAngle = (SearchAngleIndex[Z].End - SearchAngleIndex[Z].Start + 1);
		int countnumsScaleR = (SearchScaleRIndex[Z].End - SearchScaleRIndex[Z].Start + 1);
		//
		if (Flag != 0)	break;
		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
		{
			int Index = Y * NM.Node[Z].ScaleRAmount;
			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
			{
				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
				if (countnumsAngle*countnumsScaleR >= 25) {
					if ((ValidW_T > 0) && (ValidH_T > 0))			// && (NM.Contours[Z].PointAmount > 40)	 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
				else {
					//200
					if ((ValidW_T > 0) && (ValidH_T > 0) && (NM.Contours[Z].PointAmount > 50 || NM.Contours[Z].PointAmount >= NM.Contours[0].PointAmount))				 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
			}
		}
		if (StartLevel != -1)	break;
	}
	if (StartLevel == -1) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}

		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}

	//
	/////zhangyuantest
	//StartLevel = 4;

	//


	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			NumMatchesResult = 0;
			//
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}

			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			this->isrunning = 0;
			return Status;
		}
		//
		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
		{
			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
			{
				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				else {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				if (Status != TM_STATUS_OK) {
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;

				}
				//	填充对应位置的一些辅助数据，以方便后续使用 + 
				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
				Pos++;
			}
		}
	}


	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	//
	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
	{
		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + X];
			else
				RT = NSRT[Pos++];
			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
		}
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息

	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}





	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);


	}
	//////////////zhangyuantest
	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);



	//【2.6】 计算顶层金字塔所有满足要求的匹配点
	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.8f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
	{
		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + XX];
			else
				RT = NSRT[Pos++];
			int ValidW_T = SrcW_T - RT.Width + 1;
			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
			{
				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里

				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里


				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)			std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				int CadidateAmountT = 0;
				for (int Y = 0; Y < ValidH_T; Y++)
				{
					int Index = Y * ValidW_T;
					for (int X = 0; X < ValidW_T; X++)
					{
						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
						{
							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
							CadidateT[CadidateAmountT].Col = (float)X;
							CadidateT[CadidateAmountT].Row = (float)Y;
							CadidateAmountT++;
						}
					}
				}
				if (CadidateAmountT > 0)
				{
					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
					{
						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
					}
					//	把本次新增的候选点加入到队列中
					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
					CadidateAmount += CadidateAmountT;
				}
			}
		}
	}
	//  整理匹配点，保留有效匹配点
	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		//	注意赋值
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	else
	{
		if (StartLevel > 2) {
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;
		}
		else
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[StartLevel].Rect.Right - NM.Contours[StartLevel].Rect.Left + 1;
				int ContoursH = NM.Contours[StartLevel].Rect.Bottom - NM.Contours[StartLevel].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(4, StartLevel + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[StartLevel].NSRT[Cadidate[Y].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[StartLevel].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[StartLevel].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[StartLevel].NSRT[Cadidate[X].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[StartLevel].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[StartLevel].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}
		}
	}




	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time1);




	//【3】
	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	vector<double> timesdebugzy(5, 0);
	vector<vector<double>>timesdebugzy__;
	//
	int Z = StartLevel - 1;
	for (; Z >= NumLevels_Lowest; Z--)				//	递增到金字塔的上一层
	{

		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
		//vector<double> angleslevel__;
		//vector<double> scaleslevel__;
		//for (int A = 0; A < CadidateAmount; A++) {
		//	angleslevel__.push_back(NM.Node[Z + 1].Angle[Cadidate[A].AngleIndex]);
		//	scaleslevel__.push_back(NM.Node[Z + 1].ScaleR[Cadidate[A].ScaleRIndex]);
		//}
		vector<double> timesdebugzy__temp;


		start_ = static_cast<double>(cv::getTickCount());


		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}





			time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
			start_ = static_cast<double>(cv::getTickCount());



			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		timesdebugzy__temp.push_back(time0_);
		start_ = static_cast<double>(cv::getTickCount());



		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			//Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}

		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}


		////////////zhangyuantest
		//cv::Mat GradX_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradX_S, PyramidS[Z].Width * 4);
		//cv::Mat GradY_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradY_S, PyramidS[Z].Width * 4);


		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		timesdebugzy__temp.push_back(time1_);
		start_ = static_cast<double>(cv::getTickCount());



		////zhangyuantest
		//cv::Mat tstzhangyuan(PyramidS[Z].Height, PyramidS[Z].Width, CV_8UC1, PyramidS[Z].Data);
		//cv::Mat displaytstzhangyuan;
		//cv::cvtColor(tstzhangyuan, displaytstzhangyuan,cv::COLOR_GRAY2RGB);
		////
		//vector<MatchResult> zhangyuanCadidateorin;
		//////
		//vector<cv::Point> zhangyuantest;
		//vector<cv::Vec2f> zhangyuantest_shape;
		//for (int K = 0; K < CadidateAmount; K++) {
		//	zhangyuanCadidateorin.push_back(Cadidate[K]);
		//	//
		//	int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
		//	Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
		//	int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
		//	int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
		//	Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
		//	int X = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + QR1.Width/2);
		//	int Y = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + QR1.Height / 2);
		//	//
		//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = {  0, 0 ,255};
		//	//
		//	zhangyuantest.emplace_back(X,Y);
		//	zhangyuantest_shape.emplace_back(NM.Node[Z+1].Angle[Cadidate[K].AngleIndex], NM.Node[Z+1].ScaleR[Cadidate[K].ScaleRIndex]);
		//}

		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.8f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float extendsize = 4;
			float Width = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			float Height = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			//X方向为了sse凑4的倍数
			if (Width <= 2) {
				SubX = 2;
				AddX = 2;
			}
			else if (Width <= 4) {
				SubX = 3;
				AddX = 4;
			}
			else {
				SubX = 5;
				AddX = 6;
			}
			//y方向不需要凑4的倍数
			if (Height <= 2) {
				SubY = 2;
				AddY = 2;
			}
			else if (Height <= 3) {
				SubY = 3;
				AddY = 3;
			}
			else if (Height <= 4) {
				SubY = 4;
				AddY = 4;
			}
			else {
				SubY = min((int)ceil(Height), 5);
				AddY = min((int)ceil(Height), 5);
			}
			//
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + 0.4999999f + QR1.Left - SubX);       // 
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + 0.4999999f + QR1.Left + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + 0.4999999f + QR1.Top - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + 0.4999999f + QR1.Top + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			Shape_RotatedTemplate RT_zyselect;
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		timesdebugzy__temp.push_back(time2_);
		start_ = static_cast<double>(cv::getTickCount());





		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[Z].Rect.Right - NM.Contours[Z].Rect.Left + 1;
				int ContoursH = NM.Contours[Z].Rect.Bottom - NM.Contours[Z].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(2, Z + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[Z].NSRT[Cadidate[Y].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[Z].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[Z].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[Z].NSRT[Cadidate[X].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[Z].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[Z].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}

		}



		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		timesdebugzy__temp.push_back(time3_);
		start_ = static_cast<double>(cv::getTickCount());



		timesdebugzy__.push_back(timesdebugzy__temp);
	}




	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time2);





	////zhangyuantest
	//cv::Mat tstzhangyuan(PyramidS[this->NumLevels_Lowest].Height, PyramidS[this->NumLevels_Lowest].Width, CV_8UC1, PyramidS[this->NumLevels_Lowest].Data);
	//cv::Mat displaytstzhangyuan;
	//cv::cvtColor(tstzhangyuan, displaytstzhangyuan, cv::COLOR_GRAY2RGB);
	//for (int K = 0; K < CadidateAmount; K++) {
	//	//
	//	float Row = Cadidate[K].Row;											//	输出为适当的形式
	//	float Column = Cadidate[K].Col;
	//	float Angle = NM.Node[this->NumLevels_Lowest].Angle[Cadidate[K].AngleIndex];
	//	float Scale = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[K].ScaleRIndex];
	//	//
	//	if (Scale < this->ScaleMin_run) {
	//		Scale = this->ScaleMin_run;
	//	}
	//	if (Scale > this->ScaleMax_run) {
	//		Scale = this->ScaleMax_run;
	//	}
	//	//
	//	float SinValue = TM_AbsF(sinf(Angle / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Node[NumLevels_Lowest].Height + CosValue * NM.Node[NumLevels_Lowest].Width) * Scale;
	//	float Height = (SinValue * NM.Node[NumLevels_Lowest].Width + CosValue * NM.Node[NumLevels_Lowest].Height) * Scale;
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_Lowest].ScaleRAmount + Cadidate[K].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	float Y = Row - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	float X = Column - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = { 0, 0 ,255 };
	//}









	//【4】处理完成后再按照重叠程度进行一次非极大值抑制
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转和缩放模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[this->NumLevels_Lowest].Rect.Right - NM.Contours[this->NumLevels_Lowest].Rect.Left + 1;
		int ContoursH = NM.Contours[this->NumLevels_Lowest].Rect.Bottom - NM.Contours[this->NumLevels_Lowest].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		//
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			if (ValidAmountT >= NumMatchesResult) {
				break;
			}
			//
			bool Flag = true;
			PointF Center1;
			Shape_RotatedTemplate RT0 = NM.Node[this->NumLevels_Lowest].NSRT[Cadidate[Y].AngleIndex * NM.Node[this->NumLevels_Lowest].ScaleRAmount + Cadidate[Y].ScaleRIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[this->NumLevels_Lowest].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float Scale1 = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[Y].ScaleRIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[this->NumLevels_Lowest].NSRT[Cadidate[X].AngleIndex * NM.Node[this->NumLevels_Lowest].ScaleRAmount + Cadidate[X].ScaleRIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[this->NumLevels_Lowest].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float Scale2 = NM.Node[this->NumLevels_Lowest].ScaleR[Cadidate[X].ScaleRIndex];
				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);

				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
				if (OverlapArea > UnionArea * this->MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmountT++] = Cadidate[Y];
			}
		}
		CadidateAmount = ValidAmountT;
	}









	//////////////zhangyuantest
	for (; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
		vector<double> timesdebugzy__temp;
		start_ = static_cast<double>(cv::getTickCount());



		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}






			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		timesdebugzy__temp.push_back(time0_);
		start_ = static_cast<double>(cv::getTickCount());


		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}

		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}



		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		timesdebugzy__temp.push_back(time1_);
		start_ = static_cast<double>(cv::getTickCount());



		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.8f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			vector<MatchResult> resultszhangyuan;
			vector<cv::Vec2f> resultszhangyuan_shape;

			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float extendsize = 4;
			float Width = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			float Height = (SinValue * extendsize + CosValue * extendsize) * ScaleNow;   //*(1.0 / pow(2, Z))
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			//X方向为了sse凑4的倍数
			if (Width <= 2) {
				SubX = 2;
				AddX = 2;
			}
			else if (Width <= 4) {
				SubX = 3;
				AddX = 4;
			}
			else {
				SubX = 5;
				AddX = 6;
			}
			//y方向不需要凑4的倍数
			if (Height <= 2) {
				SubY = 2;
				AddY = 2;
			}
			else if (Height <= 3) {
				SubY = 3;
				AddY = 3;
			}
			else if (Height <= 4) {
				SubY = 4;
				AddY = 4;
			}
			else {
				SubY = min((int)ceil(Height), 5);
				AddY = min((int)ceil(Height), 5);
			}




			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			Shape_RotatedTemplate RT_zyselect;
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						float scoreorin = MR.Score;
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;

			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		timesdebugzy__temp.push_back(time2_);
		start_ = static_cast<double>(cv::getTickCount());



		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{
			//
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;


		}





		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		timesdebugzy__temp.push_back(time3_);
		start_ = static_cast<double>(cv::getTickCount());



		timesdebugzy__.push_back(timesdebugzy__temp);
	}








	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time3);






	int NumLevels_result = 0;



	//【5】整理匹配结果（NumLevels_Lowest层，像素级别）
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[NumLevels_result].Angle[Cadidate[Y].AngleIndex];
		Scale[Y] = NM.Node[NumLevels_result].ScaleR[Cadidate[Y].ScaleRIndex];
		//
		if (Scale[Y] < this->ScaleMin_run) {
			Scale[Y] = this->ScaleMin_run;
		}
		if (Scale[Y] > this->ScaleMax_run) {
			Scale[Y] = this->ScaleMax_run;
		}
	}




	//【6】亚像素处理
	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
	{

		if (NM.Pregeneration == 0)
		{
			//【预处理】
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) {
				std::free(NSRT_List);
				NSRT_List = NULL;
			}
			//【所有可能用到的模版索引】
			NSRT_List = (int *)malloc(NM.Node[NumLevels_result].AngleAmount * NM.Node[NumLevels_result].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			memset(NSRT_List, 255, NM.Node[NumLevels_result].AngleAmount * NM.Node[NumLevels_result].ScaleRAmount * sizeof(int));
			//
			NSRT_Amount = 0;
			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
				int AngleIndex = Cadidate[Y].AngleIndex;
				int ScaleRIndex = Cadidate[Y].ScaleRIndex;

				//zhangyuantest
				for (int X = -1; X <= 1; X++)
				{
					int AngleIndexnow = AngleIndex + X;
					if ((AngleIndexnow < SearchAngleIndex[0].Start) || (AngleIndexnow > SearchAngleIndex[0].End)) {
						continue;
					}
					for (int Y = -1; Y <= 1; Y++) {
						int ScaleRIndexnow = ScaleRIndex + Y;
						if ((ScaleRIndexnow < SearchScaleRIndex[0].Start) || (ScaleRIndexnow > SearchScaleRIndex[0].End)) {
							continue;
						}
						else {
							NSRT_List[AngleIndexnow * NM.Node[NumLevels_result].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			//【所有可能用到的旋转缩放后的模版】
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[NumLevels_result].AngleAmount; J++)
			{
				int Index = J * NM.Node[NumLevels_result].ScaleRAmount;
				for (int I = 0; I < NM.Node[NumLevels_result].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						//zhangyuantest
						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[NumLevels_result], NM.Node[NumLevels_result].Angle[J], NM.Node[NumLevels_result].ScaleR[I], NM.Node[NumLevels_result].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);

						/*if (NM.Node[0].ScaleR[I] > 1.0f)
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						else
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)			std::free(TempScore);
							if (Cadidate != NULL)			std::free(Cadidate);
							if (CadidateT != NULL)			std::free(CadidateT);
							if (GradX_S != NULL)			std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
						NM.Node[NumLevels_result].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[NumLevels_result].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[NumLevels_result].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[NumLevels_result].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;

			int ScaleRIndex = Cadidate[Y].ScaleRIndex;


			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
				}
				else
				{
					RT = NM.Node[NumLevels_result].NSRT[Cadidate[Y].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[Y].ScaleRIndex];
				}
				float Value[9];
				//zhangyuantest:sse加速测试
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
				TM_Shape_CalcPointScore(PyramidS[NumLevels_result], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
				//
				//
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}







	///zhangyuantest：微调在原始图上的位置








	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time4);







	//【7】返回最终匹配结果
	for (int K = 0; K < NumMatchesResult; K++)
	{
		//
		float SinValue = TM_AbsF(sinf(Angle[K] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[K] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Node[NumLevels_result].Height + CosValue * NM.Node[NumLevels_result].Width) * Scale[K];
		float Height = (SinValue * NM.Node[NumLevels_result].Width + CosValue * NM.Node[NumLevels_result].Height) * Scale[K];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_result].ScaleRAmount + Cadidate[K].ScaleRIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[K] = Row[K] - NM.Node[NumLevels_result].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		Column[K] = Column[K] - NM.Node[NumLevels_result].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
		for (int j = 0; j < NumLevels_result; j++) {
			Row[K] = (Row[K] * 2) + 0.5;  // 映射回上一层
			Column[K] = (Column[K] * 2) + 0.5;
		}
		//
		Row[K] += 0.5;
		Column[K] += 0.5;





		//float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		//float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		////	旋转Angle角度并缩放Scale大小后的尺寸
		//float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
		//float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
		////	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		//int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
		////	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		//Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		//Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
	}







	////zhangyuantest

	//cv::Mat tstzhangyuan(PyramidS[this->NumLevels_Lowest].Height, PyramidS[this->NumLevels_Lowest].Width, CV_8UC1, PyramidS[this->NumLevels_Lowest].Data);
	//cv::Mat displaytstzhangyuan;
	//cv::cvtColor(tstzhangyuan, displaytstzhangyuan, cv::COLOR_GRAY2RGB);
	//for (int K = 0; K < NumMatchesResult; K++) {
	//	float SinValue = TM_AbsF(sinf(Angle[K] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[K] / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Node[NumLevels_Lowest].Height + CosValue * NM.Node[NumLevels_Lowest].Width) * Scale[K];
	//	float Height = (SinValue * NM.Node[NumLevels_Lowest].Width + CosValue * NM.Node[NumLevels_Lowest].Height) * Scale[K];
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[K].AngleIndex * NM.Node[NumLevels_Lowest].ScaleRAmount + Cadidate[K].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	float Y = Row[K] - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	float X = Column[K] - NM.Node[NumLevels_Lowest].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//	displaytstzhangyuan.at<cv::Vec3b>(Y, X) = { 0, 0 ,255 };
	//}
















	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
	times_zhangyuan_.push_back(time5);



	////【7】返回最终匹配结果

	//for (int Y = 0; Y < NumMatchesResult; Y++)
	//{
	//	float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
	//	//	旋转Angle角度并缩放Scale大小后的尺寸
	//	float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
	//	float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
	//	//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
	//	int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
	//	//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
	//	Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
	//	Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
	//	//
	//}


	for (int Y = 0; Y < NumMatchesResult; Y++) {
		Row[Y] += this->offsetMaskCut_y;
		Column[Y] += this->offsetMaskCut_x;

	}







	//释放一些内存
	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
			NM.Node[Y].Angle = NULL;
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
			NM.Node[Y].ScaleR = NULL;
			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
			NM.Node[Y].ScaleC = NULL;
			if (NM.Node[Y].NSRT != NULL)
			{
				std::free(NM.Node[Y].NSRT);
			}
			NM.Node[Y].NSRT = NULL;
		}
		//std::free(NM.Node);
	}


	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//FreeMemory:
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
	delete Src;
	delete Mask;
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		std::free(PyramidS);
	}
	if (PyramidSMask != NULL)
	{
		TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
		std::free(PyramidSMask);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		std::free(NSRT);
	}
	if (NSRT_List != NULL)	std::free(NSRT_List);

	//if (SrcB.Data != NULL) free(SrcB.Data);
	this->isrunning = 0;
	return Status;
}


//patoriginal

int PMAlignTool::Find_Scaled_Shape_Model_original(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
{



	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;


	//////zhangyuantest
	start = static_cast<double>(cv::getTickCount());





	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
	//
	HBitmap* Src = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat srcmat, srcmat_cut;
	if (this->flagMask == 0) {
		//
		//Src = Src1;
		//
		Src->Height = Src1->Height;
		Src->Width = Src1->Width;
		Src->Stride = Src1->Stride;
		Src->Data = Src1->Data;
	}
	else {
		//
		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;
		//
		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		//
		for (int r = 0; r < heightcut; r++) {
			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
			}
			for (; c < widthcut; c++) {
				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
			}
		}
		//
		Src->Height = heightcut;
		Src->Width = widthcut;
		Src->Stride = srcmat_cut.step;
		Src->Data = srcmat_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = srcmat_cut.step;
		Mask->Data = this->ImageMaskCut.data;
	}
	//
	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_train;


	//【1】整理参数
	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	//
	Shape_Model NM = *(Shape_Model *)this->ModelID;
	//
	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
	//【1203zhangyuantest】


	if (this->AngleExtent_run < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->ScaleMax_run < this->ScaleMin_run) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->AngleStep_run < 0)			this->AngleStep_run = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
	if (this->AngleStep_run > 11.25f)		this->AngleStep_run = 11.25f;
	if (this->AngleExtent_run >= 360)		this->AngleExtent_run = 360;
	if (this->ScaleMin_run < 0)			this->ScaleMin_run = 0;
	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
	if (this->ScaleMax_run < ScaleMin_run)	this->ScaleMax_run = this->ScaleMin_run;
	if (this->ScaleStep_run < 0)			this->ScaleStep_run = 0.0f;




	//【处理角度步长】
	vector<float> AngleStarts_levels(NumLevelsOut, this->AngleStart_run);
	vector<float> AngleExtents_levels(NumLevelsOut, this->AngleExtent_run);
	vector<float> AngleSteps_levels;
	if (this->AngleStep_run < Accurateness) {
		//角度步长需要自动计算
		this->AngleStep_run = this->AngleStep_auto;	//	转换为角度	
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		AngleSteps_levels = this->AngleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levels[Y]);
		}
	}
	else {
		//角度步长不需要自动计算
		TM_CorrectAngle(this->AngleStart_run, this->AngleExtent_run, this->AngleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float AngleSteps_levelsY = this->AngleStep_run*pow(2, Y);
			TM_CorrectAngle(AngleStarts_levels[Y], AngleExtents_levels[Y], AngleSteps_levelsY);
			AngleSteps_levels.push_back(AngleSteps_levelsY);
		}
	}


	//【处理缩放步长】
	vector<float> ScaleMins_levels(NumLevelsOut, this->ScaleMin_run);
	vector<float> ScaleMaxs_levels(NumLevelsOut, this->ScaleMax_run);
	vector<float> ScaleSteps_levels = this->ScaleSteps_auto;
	if (this->ScaleStep_run < Accurateness) {
		//缩放步长需要自动计算
		if (abs(this->ScaleMax_run - this->ScaleMin_run) > Accurateness) {
			this->ScaleStep_run = this->ScaleStep_auto;    ///5
		}
		else {
			this->ScaleStep_run = 0;
		}
		//
		if (this->ScaleStep_run > Accurateness) {
			TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		}
		//
		ScaleSteps_levels = this->ScaleSteps_auto;
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			if (abs(this->ScaleMax_run - this->ScaleMin_run) < Accurateness) {
				ScaleSteps_levels[Y] = 0;
			}
			if (ScaleSteps_levels[Y] > Accurateness) {
				TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levels[Y]);
			}
		}
	}
	else {
		//缩放步长不需要自动计算
		TM_CorrectScale(this->ScaleMin_run, this->ScaleMax_run, this->ScaleStep_run);
		//
		for (int Y = 0; Y < NumLevelsOut; Y++) {
			float ScaleSteps_levelsY = this->ScaleStep_run*pow(2, Y);
			TM_CorrectScale(ScaleMins_levels[Y], ScaleMaxs_levels[Y], ScaleSteps_levelsY);
			ScaleSteps_levels.push_back(ScaleSteps_levelsY);
		}
	}

	//zhangyuandebug
	vector<vector<float>> angleslevel_pass(NumLevelsOut);
	vector<vector<float>> scaleslevel_pass(NumLevelsOut);
	//
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		int AngleAmount = (int)(AngleExtents_levels[Y] / AngleSteps_levels[Y]) + 1;						//	要不要+1呢
		int ScaleRAmount = (int)((ScaleMaxs_levels[Y] - ScaleMins_levels[Y]) / ScaleSteps_levels[Y]) + 1;
		if (ScaleSteps_levels[Y] < Accurateness) {
			ScaleRAmount = 1;
		}
		//
		NM.Node[Y].AngleAmount = AngleAmount;
		NM.Node[Y].ScaleRAmount = ScaleRAmount;
		//
		NM.Node[Y].Angle = (float *)calloc(NM.Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
		NM.Node[Y].ScaleR = (float *)calloc(NM.Node[Y].ScaleRAmount, sizeof(float));
		NM.Node[Y].ScaleC = NULL;
		//
		if (NM.Node[Y].Angle == NULL || NM.Node[Y].ScaleR == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
		//
		for (int X = 0; X < AngleAmount; X++) {
			NM.Node[Y].Angle[X] = AngleStarts_levels[Y] + X * AngleSteps_levels[Y];				//	最顶层的角度，按AngleStep进行量化
			////zhangyuantest
			angleslevel_pass[Y].push_back(NM.Node[Y].Angle[X]);
		}
		for (int X = 0; X < ScaleRAmount; X++) {
			NM.Node[Y].ScaleR[X] = ScaleMins_levels[Y] + X * ScaleSteps_levels[Y];				//	最顶层的缩放值，按照ScaleRStep进行缩放
			////zhangyuantest
			scaleslevel_pass[Y].push_back(NM.Node[Y].ScaleR[X]);
		}
		//
		NM.Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(NM.Node[Y].AngleAmount * NM.Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
		if (NM.Node[Y].NSRT == NULL) {
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			this->isrunning = 0;
			return TM_STATUS_INVALIDPARAMETER;
		}
	}



	int Status = TM_STATUS_OK;
	//
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//zhangyuantest
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//

	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ((PyramidS == NULL) || (PyramidSMask == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}



	//20241204zhangyuantest
	//	最底层的角度的搜索对应的索引范围（量化）
	for (int Y = 0; Y < NumLevelsOut; Y++) {
		SearchAngleIndex[Y].Start = 0;
		SearchAngleIndex[Y].End = NM.Node[Y].AngleAmount - 1;
		SearchScaleRIndex[Y].Start = 0;
		SearchScaleRIndex[Y].End = NM.Node[Y].ScaleRAmount - 1;
	}



	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【2】在合适的最顶层金字塔做粗匹配
	//【2.1】创建金字塔
	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
		//zhangyuantest
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
	}
	//
	if (Status != TM_STATUS_OK) {
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	//【2.2】找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	//
	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
	{
		int countnumsAngle = (SearchAngleIndex[Z].End - SearchAngleIndex[Z].Start + 1);
		int countnumsScaleR = (SearchScaleRIndex[Z].End - SearchScaleRIndex[Z].Start + 1);
		//
		if (Flag != 0)	break;
		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
		{
			int Index = Y * NM.Node[Z].ScaleRAmount;
			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
			{
				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
				if (countnumsAngle*countnumsScaleR >= 25) {
					if ((ValidW_T > 0) && (ValidH_T > 0))			// && (NM.Contours[Z].PointAmount > 40)	 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
				else {
					//200
					if ((ValidW_T > 0) && (ValidH_T > 0) && (NM.Contours[Z].PointAmount > 50 || NM.Contours[Z].PointAmount >= NM.Contours[0].PointAmount))				 // && (NM.Contours->PointAmount>30)									//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = Z;
						Flag = 1;
						break;
					}
				}
			}
		}
		if (StartLevel != -1)	break;
	}
	if (StartLevel == -1) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}

		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}

	//



	//


	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			NumMatchesResult = 0;
			//
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}

			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			this->isrunning = 0;
			return Status;
		}
		//
		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
		{
			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
			{
				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				else {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
				}
				if (Status != TM_STATUS_OK) {
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;

				}
				//	填充对应位置的一些辅助数据，以方便后续使用 + 
				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
				Pos++;
			}
		}
	}


	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	//
	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
	{
		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + X];
			else
				RT = NSRT[Pos++];
			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
		}
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息

	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}

		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);

		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}





	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, this->Contrasts_auto[StartLevel]);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);


	}
	//////////////zhangyuantest
	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);



	//【2.6】 计算顶层金字塔所有满足要求的匹配点
	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.9f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
	{
		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[StartLevel].NSRT[Index + XX];
			else
				RT = NSRT[Pos++];
			int ValidW_T = SrcW_T - RT.Width + 1;
			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
			{
				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里

				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里


				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}

					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)			std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
					delete Src;
					delete Mask;
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
					}
					if (PyramidSMask != NULL)
					{
						TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
						std::free(PyramidSMask);
					}
					if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
					{
						for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
						{
							if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
							NM.Node[Y].Angle = NULL;
							//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
							if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
							NM.Node[Y].ScaleR = NULL;
							if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
							NM.Node[Y].ScaleC = NULL;
							if (NM.Node[Y].NSRT != NULL)
							{
								std::free(NM.Node[Y].NSRT);
							}
							NM.Node[Y].NSRT = NULL;
						}
						//std::free(NM.Node);
					}
					if (NSRT != NULL)
					{
						for (int Z = 0; Z < NSRT_Amount; Z++)
						{
							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
						}
						std::free(NSRT);
					}
					if (NSRT_List != NULL)	std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					this->isrunning = 0;
					return Status;
				}

				int CadidateAmountT = 0;
				for (int Y = 0; Y < ValidH_T; Y++)
				{
					int Index = Y * ValidW_T;
					for (int X = 0; X < ValidW_T; X++)
					{
						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
						{
							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
							CadidateT[CadidateAmountT].Col = (float)X;
							CadidateT[CadidateAmountT].Row = (float)Y;
							CadidateAmountT++;
						}
					}
				}
				if (CadidateAmountT > 0)
				{
					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
					{
						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
					}
					//	把本次新增的候选点加入到队列中
					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
					CadidateAmount += CadidateAmountT;
				}
			}
		}
	}
	//  整理匹配点，保留有效匹配点
	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;
		//
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		//	注意赋值
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		delete Src;
		delete Mask;
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
		}
		if (PyramidSMask != NULL)
		{
			TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
			std::free(PyramidSMask);
		}
		if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
		{
			for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
			{
				if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
				NM.Node[Y].Angle = NULL;
				//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
				if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
				NM.Node[Y].ScaleR = NULL;
				if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
				NM.Node[Y].ScaleC = NULL;
				if (NM.Node[Y].NSRT != NULL)
				{
					std::free(NM.Node[Y].NSRT);
				}
				NM.Node[Y].NSRT = NULL;
			}
			//std::free(NM.Node);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			std::free(NSRT);
		}
		if (NSRT_List != NULL)	std::free(NSRT_List);
		//if (SrcB.Data != NULL) free(SrcB.Data);
		this->isrunning = 0;
		return Status;
	}
	else
	{
		if (StartLevel > 2) {
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
						{
							Flag = false;	//	找到了相同的数据了，可以退出了
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmountT++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmountT;
		}
		else
		{
			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[StartLevel].Rect.Right - NM.Contours[StartLevel].Rect.Left + 1;
				int ContoursH = NM.Contours[StartLevel].Rect.Bottom - NM.Contours[StartLevel].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(4, StartLevel + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[StartLevel].NSRT[Cadidate[Y].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[StartLevel].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[StartLevel].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[StartLevel].NSRT[Cadidate[X].AngleIndex * NM.Node[StartLevel].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[StartLevel].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[StartLevel].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}
		}
	}




	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【3】
	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	vector<double> timesdebugzy(5, 0);
	int Z = StartLevel - 1;
	for (; Z >= 0; Z--)				//	递增到金字塔的上一层
	{

		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
		//vector<double> angleslevel__;
		//vector<double> scaleslevel__;
		//for (int A = 0; A < CadidateAmount; A++) {
		//	angleslevel__.push_back(NM.Node[Z + 1].Angle[Cadidate[A].AngleIndex]);
		//	scaleslevel__.push_back(NM.Node[Z + 1].ScaleR[Cadidate[A].ScaleRIndex]);
		//}



		start_ = static_cast<double>(cv::getTickCount());


		vector<int> CadidatesAngleIndex_nowlevel;
		vector<int> CadidatesScaleIndex_nowlevel;
		for (int K = 0; K < CadidateAmount; K++)
		{
			//zhangyuantest:首先获取当前结果对应的缩放和旋转值，判断当前层和它最接近的索引
			float CadidatekAngle = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float CadidatekScale = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			//
			int CadidateKAngleIndex_nowlevel = 0;
			int CadidateKScaleIndex_nowlevel = 0;
			//
			double subanglemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].AngleAmount; i++) {
				if (abs(NM.Node[Z].Angle[i] - CadidatekAngle) < subanglemin) {
					CadidateKAngleIndex_nowlevel = i;
					subanglemin = abs(NM.Node[Z].Angle[i] - CadidatekAngle);
				}
				else {
					break;
				}
			}
			//
			double subscalemin = MaxDouble;
			for (int i = 0; i < NM.Node[Z].ScaleRAmount; i++) {
				if (abs(NM.Node[Z].ScaleR[i] - CadidatekScale) < subscalemin) {
					CadidateKScaleIndex_nowlevel = i;
					subscalemin = abs(NM.Node[Z].ScaleR[i] - CadidatekScale);
				}
				else {
					break;
				}
			}
			//
			CadidatesAngleIndex_nowlevel.push_back(CadidateKAngleIndex_nowlevel);
			CadidatesScaleIndex_nowlevel.push_back(CadidateKScaleIndex_nowlevel);
		}






		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);
				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				//
				int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[Z].ScaleRAmount;
					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
					{
						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
						{
							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}

				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}





			time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
			start_ = static_cast<double>(cv::getTickCount());



			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[Z].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], false, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}

							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}


		time0_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[0] += time0_;
		start_ = static_cast<double>(cv::getTickCount());



		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			//Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, this->Contrasts_auto[Z]);
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);


		}


		////////////zhangyuantest
		//cv::Mat GradX_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradX_S, PyramidS[Z].Width * 4);
		//cv::Mat GradY_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradY_S, PyramidS[Z].Width * 4);


		time1_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[1] += time1_;
		start_ = static_cast<double>(cv::getTickCount());





		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;

		}
		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.9f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{

			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(CadidatesAngleIndex_nowlevel[K], SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(CadidatesScaleIndex_nowlevel[K], SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			////zhangyuantest:直接用2会有部分目标漏检，范围不够大，在这里把范围做成动态
			float AngleNow = NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex];
			float ScaleNow = NM.Node[Z + 1].ScaleR[Cadidate[K].ScaleRIndex];
			float SinValue = TM_AbsF(sinf(DEG2RAD(AngleNow)));
			float CosValue = TM_AbsF(cosf(DEG2RAD(AngleNow)));
			float Width = (SinValue * 4 + CosValue * 4) * ScaleNow;
			float Height = (SinValue * 4 + CosValue * 4) * ScaleNow;
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			if (Width <= 2) {
				SubX = 2;
				AddX = 2;
			}
			else if (Width <= 4) {
				SubX = 3;
				AddX = 4;
			}
			else {
				SubX = 5;
				AddX = 6;
			}
			if (Height <= 2) {
				SubY = 2;
				AddY = 2;
			}
			else {
				SubY = min((int)ceil(Height), 5);
				AddY = min((int)ceil(Height), 5);
			}




			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(CadidatesAngleIndex_nowlevel[K] - 4, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(CadidatesAngleIndex_nowlevel[K] + 4, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(CadidatesScaleIndex_nowlevel[K] - 4, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(CadidatesScaleIndex_nowlevel[K] + 4, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[Z].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[Z].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
					for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界{
					{
						if (Y >= 0) {
							StartYY = Y;
							break;
						}
					}
					for (int Y = EndY; Y >= StartY; Y--) {
						if ((Y + RT.Height) <= PyramidS[Z].Height) {
							EndYY = Y;
							break;
						}
					}
					for (int X = StartX; X <= EndX; X++) {
						if (X >= 0) {
							StartXX = X;
							break;
						}
					}
					for (int X = EndX; X >= StartX; X--) {
						if ((X + RT.Width) <= PyramidS[Z].Width) {
							EndXX = X;
							break;
						}
					}
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						//zhangyuantest:重要函数
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//Status = TM_Shape_UpdateLocalMaxInfo(PyramidS[Z], RT, J, I, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
			}
		}
		CadidateAmount = ValidAmount;





		time2_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[2] += time2_;
		start_ = static_cast<double>(cv::getTickCount());





		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			//
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			delete Src;
			delete Mask;
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
			}
			if (PyramidSMask != NULL)
			{
				TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
				std::free(PyramidSMask);
			}
			if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
					NM.Node[Y].Angle = NULL;
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
					NM.Node[Y].ScaleR = NULL;
					if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
					NM.Node[Y].ScaleC = NULL;
					if (NM.Node[Y].NSRT != NULL)
					{
						std::free(NM.Node[Y].NSRT);
					}
					NM.Node[Y].NSRT = NULL;
				}
				//std::free(NM.Node);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				std::free(NSRT);
			}
			if (NSRT_List != NULL)	std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			this->isrunning = 0;
			return Status;
		}
		else
		{

			////
			//int ValidAmountT = 1;							//	第一个肯定是可以的
			//qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			//for (int Y = 1; Y < CadidateAmount; Y++)
			//{
			//	bool Flag = true;
			//	for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
			//	{
			//		if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
			//		{
			//			if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
			//			{
			//				Flag = false;	//	找到了相同的数据了，可以退出了
			//				break;
			//			}
			//		}
			//	}
			//	if (Flag == true)
			//	{
			//		Cadidate[ValidAmountT++] = Cadidate[Y];
			//	}
			//}
			//CadidateAmount = ValidAmountT;


			////2024.12.13:zhangyuantest,每一层金字塔都做非极大值抑制
			if (CadidateAmount > 1)
			{
				int ValidAmountT = 1;
				qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
				//	未旋转和缩放模板的有效边缘点的尺寸
				int ContoursW = NM.Contours[Z].Rect.Right - NM.Contours[Z].Rect.Left + 1;
				int ContoursH = NM.Contours[Z].Rect.Bottom - NM.Contours[Z].Rect.Top + 1;				//	未做任何旋转的模板尺寸
				//
				for (int Y = 1; Y < CadidateAmount; Y++)
				{
					if (ValidAmountT >= NumMatchesResult * pow(2, Z + 1)) {   //pow(2, Z)
						break;
					}
					//
					bool Flag = true;
					PointF Center1;
					Shape_RotatedTemplate RT0 = NM.Node[Z].NSRT[Cadidate[Y].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[Y].ScaleRIndex];
					//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
					Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
					Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
					float Angle1 = -NM.Node[Z].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
					float Scale1 = NM.Node[Z].ScaleR[Cadidate[Y].ScaleRIndex];
					for (int X = 0; X < ValidAmountT; X++)
					{
						PointF Center2;
						Shape_RotatedTemplate RT1 = NM.Node[Z].NSRT[Cadidate[X].AngleIndex * NM.Node[Z].ScaleRAmount + Cadidate[X].ScaleRIndex];
						Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
						Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
						float Angle2 = -NM.Node[Z].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
						float Scale2 = NM.Node[Z].ScaleR[Cadidate[X].ScaleRIndex];
						//	计算任意两个多边形的重叠面积
						//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
						//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
						float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
						//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
						float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
						if (OverlapArea > UnionArea * this->MaxOverlap_run &&
							abs(Cadidate[X].AngleIndex - Cadidate[Y].AngleIndex) < 1 &&
							abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 1)  //如果是同一个上层   || abs(Cadidate[X].ScaleRIndex - Cadidate[Y].ScaleRIndex) < 9)
						{
							Flag = false;
							break;
						}
					}
					if (Flag == true)  // ||  Cadidate[Y].Score > NewMinScore*1.1111
					{
						Cadidate[ValidAmountT++] = Cadidate[Y];
					}
				}
				CadidateAmount = ValidAmountT;
			}
		}




		////zhangyuantest:打印当前金字塔层所有结果的缩放旋转系数
		//vector<double> angleslevel;
		//vector<double> scaleslevel;
		//for (int A = 0; A < CadidateAmount; A++) {
		//	angleslevel.push_back(NM.Node[Z].Angle[Cadidate[A].AngleIndex]);
		//	scaleslevel.push_back(NM.Node[Z].ScaleR[Cadidate[A].ScaleRIndex]);
		//}






		time3_ = ((double)cv::getTickCount() - start_) / cv::getTickFrequency() * 1000;
		timesdebugzy[3] += time3_;
		start_ = static_cast<double>(cv::getTickCount());


	}




	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());





	//【4】处理完成后再按照重叠程度进行一次非极大值抑制
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转和缩放模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[0].Rect.Right - NM.Contours[0].Rect.Left + 1;
		int ContoursH = NM.Contours[0].Rect.Bottom - NM.Contours[0].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		//
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			if (ValidAmountT >= NumMatchesResult) {
				break;
			}
			//
			bool Flag = true;
			PointF Center1;
			Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float Scale1 = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[X].ScaleRIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float Scale2 = NM.Node[0].ScaleR[Cadidate[X].ScaleRIndex];
				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);

				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
				if (OverlapArea > UnionArea * this->MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmountT++] = Cadidate[Y];
			}
		}
		CadidateAmount = ValidAmountT;
	}





	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【5】整理匹配结果（像素级别）
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
		Scale[Y] = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
		//
		if (Scale[Y] < this->ScaleMin_run) {
			Scale[Y] = this->ScaleMin_run;
		}
		if (Scale[Y] > this->ScaleMax_run) {
			Scale[Y] = this->ScaleMax_run;
		}
	}





	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//【6】亚像素处理
	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
	{

		if (NM.Pregeneration == 0)
		{
			//【预处理】
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				std::free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) {
				std::free(NSRT_List);
				NSRT_List = NULL;
			}
			//【所有可能用到的模版索引】
			NSRT_List = (int *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			memset(NSRT_List, 255, NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(int));
			//
			NSRT_Amount = 0;
			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
				int AngleIndex = Cadidate[Y].AngleIndex;
				int ScaleRIndex = Cadidate[Y].ScaleRIndex;
				////原始版本
				//if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
				//{
				//	for (int X = -1; X <= 1; X++)
				//	{
				//		if (NSRT_List[(AngleIndex + X) * NM.Node[0].ScaleRAmount + ScaleRIndex] == -1)
				//		{
				//			NSRT_List[(AngleIndex + X) * NM.Node[0].ScaleRAmount + ScaleRIndex] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
				//			NSRT_Amount++;								//	数量加1 
				//		}
				//	}
				//}
				//if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
				//{
				//	for (int X = -1; X <= 1; X++)
				//	{
				//		if (NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex + X] == -1)
				//		{
				//			NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex + X] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
				//			NSRT_Amount++;								//	数量加1 
				//		}
				//	}
				//}
				//if (NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex] == -1)
				//{
				//	NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
				//	NSRT_Amount++;								//	数量加1 
				//}


				//zhangyuantest
				for (int X = -1; X <= 1; X++)
				{
					int AngleIndexnow = AngleIndex + X;
					if ((AngleIndexnow < SearchAngleIndex[0].Start) || (AngleIndexnow > SearchAngleIndex[0].End)) {
						continue;
					}
					for (int Y = -1; Y <= 1; Y++) {
						int ScaleRIndexnow = ScaleRIndex + Y;
						if ((ScaleRIndexnow < SearchScaleRIndex[0].Start) || (ScaleRIndexnow > SearchScaleRIndex[0].End)) {
							continue;
						}
						else {
							NSRT_List[AngleIndexnow * NM.Node[0].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}
			//【所有可能用到的旋转缩放后的模版】
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				delete Src;
				delete Mask;
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
				}
				if (PyramidSMask != NULL)
				{
					TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
					std::free(PyramidSMask);
				}
				if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
				{
					for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
					{
						if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
						NM.Node[Y].Angle = NULL;
						//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
						if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
						NM.Node[Y].ScaleR = NULL;
						if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
						NM.Node[Y].ScaleC = NULL;
						if (NM.Node[Y].NSRT != NULL)
						{
							std::free(NM.Node[Y].NSRT);
						}
						NM.Node[Y].NSRT = NULL;
					}
					//std::free(NM.Node);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					std::free(NSRT);
				}
				if (NSRT_List != NULL)	std::free(NSRT_List);

				//if (SrcB.Data != NULL) free(SrcB.Data);
				this->isrunning = 0;
				return Status;
			}
			for (int J = 0; J < NM.Node[0].AngleAmount; J++)
			{
				int Index = J * NM.Node[0].ScaleRAmount;
				for (int I = 0; I < NM.Node[0].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						//zhangyuantest
						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);

						/*if (NM.Node[0].ScaleR[I] > 1.0f)
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						else
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)			std::free(TempScore);
							if (Cadidate != NULL)			std::free(Cadidate);
							if (CadidateT != NULL)			std::free(CadidateT);
							if (GradX_S != NULL)			std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							delete Src;
							delete Mask;
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
							}
							if (PyramidSMask != NULL)
							{
								TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
								std::free(PyramidSMask);
							}
							if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
							{
								for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
								{
									if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
									NM.Node[Y].Angle = NULL;
									//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
									if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
									NM.Node[Y].ScaleR = NULL;
									if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
									NM.Node[Y].ScaleC = NULL;
									if (NM.Node[Y].NSRT != NULL)
									{
										std::free(NM.Node[Y].NSRT);
									}
									NM.Node[Y].NSRT = NULL;
								}
								//std::free(NM.Node);
							}
							if (NSRT != NULL)
							{
								for (int Z = 0; Z < NSRT_Amount; Z++)
								{
									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
								}
								std::free(NSRT);
							}
							if (NSRT_List != NULL)	std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}
						NM.Node[0].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[0].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[0].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[0].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;

			int ScaleRIndex = Cadidate[Y].ScaleRIndex;


			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
				}
				else
				{
					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex];
				}
				float Value[9];
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
				//
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}










	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	//【7】返回最终匹配结果

	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
		float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + 1.0*Height / 2;
		Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + 1.0*Width / 2;
		//
	}


	for (int Y = 0; Y < NumMatchesResult; Y++) {
		Row[Y] += this->offsetMaskCut_y;
		Column[Y] += this->offsetMaskCut_x;

		//Row[Y] += 0.5;
		//Column[Y] += 0.5;
		//Angle[Y] *= -1;
	}







	//释放一些内存
	if (NM.Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NM.Reserved; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM.Node[Y].Angle != NULL)	std::free(NM.Node[Y].Angle);
			NM.Node[Y].Angle = NULL;
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM.Node[Y].ScaleR != NULL)	std::free(NM.Node[Y].ScaleR);
			NM.Node[Y].ScaleR = NULL;
			if (NM.Node[Y].ScaleC != NULL)	std::free(NM.Node[Y].ScaleC);
			NM.Node[Y].ScaleC = NULL;
			if (NM.Node[Y].NSRT != NULL)
			{
				std::free(NM.Node[Y].NSRT);
			}
			NM.Node[Y].NSRT = NULL;
		}
		//std::free(NM.Node);
	}


	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//FreeMemory:
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
	delete Src;
	delete Mask;
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		std::free(PyramidS);
	}
	if (PyramidSMask != NULL)
	{
		TM_FreeGaussPyramid(PyramidSMask, NumLevelsOut, true);
		std::free(PyramidSMask);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		std::free(NSRT);
	}
	if (NSRT_List != NULL)	std::free(NSRT_List);

	//if (SrcB.Data != NULL) free(SrcB.Data);
	this->isrunning = 0;
	return Status;
}






int PMAlignTool::TM_Edge_Sobel_Src(HBitmap Src, float *GradientX, float *GradientY, int MinContrast)
{
	int Width = Src.Width, Height = Src.Height, Stride = Src.Stride;
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	memcpy(Second, Src.Data, 1);
	memcpy(Second + 1, Src.Data, Width);													//	拷贝数据到中间位置
	memcpy(Second + (Width + 1), Src.Data + (Width - 1), 1);

	memcpy(First, Second, (Width + 2));														//	第一行和第二行一样

	memcpy(Third, Src.Data + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src.Data + Stride, Width);
	memcpy(Third + (Width + 1), Src.Data + Stride + (Width - 1), 1);

	int BlockSize = 8, Block = Width / BlockSize;




	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src.Data + Y * Stride;
		float *LinePX = GradientX + Y * Width;
		float *LinePY = GradientY + Y * Width;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			memcpy(Third, Second, (Width + 2));
		}
		else
		{
			memcpy(Third, Src.Data + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			memcpy(Third + (Width + 1), Src.Data + (Y + 1) * Stride + (Width - 1), 1);
		}
		__m128 InvMinC = _mm_set1_ps(1.0f / MinContrast);
		//
		for (int X = 0; X < Block * BlockSize; X += BlockSize)
		{
			__m128i FirstP0 = _mm_loadl_epi64((__m128i *)(First + X));
			__m128i FirstP1 = _mm_loadl_epi64((__m128i *)(First + X + 1));
			__m128i FirstP2 = _mm_loadl_epi64((__m128i *)(First + X + 2));
			__m128i SecondP0 = _mm_loadl_epi64((__m128i *)(Second + X));
			__m128i SecondP2 = _mm_loadl_epi64((__m128i *)(Second + X + 2));
			__m128i ThirdP0 = _mm_loadl_epi64((__m128i *)(Third + X));
			__m128i ThirdP1 = _mm_loadl_epi64((__m128i *)(Third + X + 1));
			__m128i ThirdP2 = _mm_loadl_epi64((__m128i *)(Third + X + 2));

			__m128i LowX1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, ThirdP0), ones_);
			__m128i LowX2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(SecondP0, SecondP2), Inv254_);
			__m128i LowX3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP2, ThirdP2), Invones_);
			__m128i LowY1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, FirstP2), ones_);
			__m128i LowY2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP1, ThirdP1), Inv254_);
			__m128i LowY3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, ThirdP2), Invones_);

			//	X0	X1	X2	X3	X4	X5	X6	X7
			__m128i LowX = _mm_add_epi16(_mm_add_epi16(LowX1, LowX2), LowX3);
			//	Y0	Y1	Y2	Y3	Y4	Y5	Y6	Y7
			__m128i LowY = _mm_add_epi16(_mm_add_epi16(LowY1, LowY2), LowY3);
			//	X0	Y0	X1	Y1	X2	Y2	X3	Y3
			__m128i LowXY = _mm_unpacklo_epi16(LowX, LowY);
			//	X4	Y4	X5	Y5	X6	Y6	X7	Y7
			__m128i HighXY = _mm_unpackhi_epi16(LowX, LowY);
			//	X0 * X0 + Y0 * Y0		X1 * X1 + Y1 * Y1		X2 * X2 + Y2 * Y2		X3 * X3 + Y3 * Y3	
			__m128i MagLI = _mm_madd_epi16(LowXY, LowXY);
			//	X4 * X4 + Y4 * Y4		X5 * X5 + Y5 * Y5		X6 * X6 + Y6 * Y6		X7 * X7 + Y7 * Y7	
			__m128i MagHI = _mm_madd_epi16(HighXY, HighXY);

			//__m128 MagL = _mm_sqrt_ps(_mm_cvtepi32_ps(MagLI));
			//__m128 MagH = _mm_sqrt_ps(_mm_cvtepi32_ps(MagHI));
			//__m128 InvMagL = _mm_rcp_ps(MagL);
			//__m128 InvMagH = _mm_rcp_ps(MagH);

			////	如果小于最小对比度，则把对应的值赋值为0
			//__m128 FlagL = _mm_cmplt_ps(MagL, MinC);
			//__m128 FlagH = _mm_cmplt_ps(MagH, MinC);

			__m128 InvMagL = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagLI));	//	会不会溢出呢
			__m128 InvMagH = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagHI));

			//	如果小于最小对比度，则把对应的值赋值为0
			__m128 FlagL = _mm_cmpge_ps(InvMagL, InvMinC);
			__m128 FlagH = _mm_cmpge_ps(InvMagH, InvMinC);


			//	小于某个值就直接设置为0值，这样就不对对结果的得分产生影响，否则原图中一些平坦的区域的得分也会很高的（比如GradX = 1, GradY = 2）这种
			_mm_storeu_ps(LinePX + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowX)), InvMagL), zeros_, FlagL));
			_mm_storeu_ps(LinePX + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowX, 8))), InvMagH), zeros_, FlagH));
			_mm_storeu_ps(LinePY + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowY)), InvMagL), zeros_, FlagL));
			_mm_storeu_ps(LinePY + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowY, 8))), InvMagH), zeros_, FlagH));
		}

		for (int X = Block * BlockSize; X < Width; X++)
		{
			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			float Mag = sqrtf(DeriX * DeriX + DeriY * DeriY + 0.0f);
			if (Mag < MinContrast)
			{
				LinePX[X] = 0;
				LinePY[X] = 0;
			}
			else  //	归一化的梯度 
			{
				LinePX[X] = DeriX / Mag;
				LinePY[X] = DeriY / Mag;
			}
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;
}





int PMAlignTool::TM_Edge_Sobel_Src(HBitmap Src, HBitmap Mask, float *GradientX, float *GradientY, int MinContrast)
{
	int Width = Src.Width, Height = Src.Height, Stride = Src.Stride;
	int BlockSize = 8, Block = Width / BlockSize;
	//
	//处理SRC
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;
	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2);
	unsigned char *Third = RowCopy + (Width + 2) * 2;
	memcpy(Second, Src.Data, 1);
	memcpy(Second + 1, Src.Data, Width);													//	拷贝数据到中间位置
	memcpy(Second + (Width + 1), Src.Data + (Width - 1), 1);
	memcpy(First, Second, (Width + 2));
	memcpy(Third, Src.Data + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src.Data + Stride, Width);
	memcpy(Third + (Width + 1), Src.Data + Stride + (Width - 1), 1);
	//处理Mask
	unsigned char *RowCopyMask = (unsigned char *)malloc((Width + 2) * 3);
	if (RowCopyMask == NULL) {
		std::free(RowCopy);
		return TM_STATUS_OUTOFMEMORY;
	}
	unsigned char *FirstMask = RowCopyMask;
	unsigned char *SecondMask = RowCopyMask + (Width + 2);
	unsigned char *ThirdMask = RowCopyMask + (Width + 2) * 2;
	memcpy(SecondMask, Mask.Data, 1);
	memcpy(SecondMask + 1, Mask.Data, Width);													//	拷贝数据到中间位置
	memcpy(SecondMask + (Width + 1), Mask.Data + (Width - 1), 1);
	memcpy(FirstMask, SecondMask, (Width + 2));
	memcpy(ThirdMask, Mask.Data + Stride, 1);													//	拷贝第二行数据
	memcpy(ThirdMask + 1, Mask.Data + Stride, Width);
	memcpy(ThirdMask + (Width + 1), Mask.Data + Stride + (Width - 1), 1);
	//
	__m128 InvMinC = _mm_set1_ps(1.0f / MinContrast);
	//
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src.Data + Y * Stride;
		unsigned char *MaskPS = Mask.Data + Y * Stride;
		//
		float *LinePX = GradientX + Y * Width;
		float *LinePY = GradientY + Y * Width;
		if (Y != 0) {
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
			unsigned char *TempMask = FirstMask; FirstMask = SecondMask; SecondMask = ThirdMask; ThirdMask = TempMask;
		}
		if (Y == Height - 1) {
			memcpy(Third, Second, (Width + 2));
			memcpy(ThirdMask, SecondMask, (Width + 2));
		}
		else {
			memcpy(Third, Src.Data + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			memcpy(Third + (Width + 1), Src.Data + (Y + 1) * Stride + (Width - 1), 1);
			//
			memcpy(ThirdMask, Mask.Data + (Y + 1) * Stride, 1);
			memcpy(ThirdMask + 1, Mask.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			memcpy(ThirdMask + (Width + 1), Mask.Data + (Y + 1) * Stride + (Width - 1), 1);
		}
		//
		int X = 0;
		for (; X < Block * BlockSize; X += BlockSize)
		{
			__m128i FirstP0Mask = _mm_loadl_epi64((__m128i *)(FirstMask + X));
			__m128i FirstP1Mask = _mm_loadl_epi64((__m128i *)(FirstMask + X + 1));
			__m128i FirstP2Mask = _mm_loadl_epi64((__m128i *)(FirstMask + X + 2));
			__m128i SecondP0Mask = _mm_loadl_epi64((__m128i *)(SecondMask + X));
			__m128i SecondP2Mask = _mm_loadl_epi64((__m128i *)(SecondMask + X + 2));
			__m128i ThirdP0Mask = _mm_loadl_epi64((__m128i *)(ThirdMask + X));
			__m128i ThirdP1Mask = _mm_loadl_epi64((__m128i *)(ThirdMask + X + 1));
			__m128i ThirdP2Mask = _mm_loadl_epi64((__m128i *)(ThirdMask + X + 2));
			__m128i SurroundingMaskFlag = _mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(_mm_and_si128(FirstP0Mask, FirstP1Mask)
				, FirstP2Mask), SecondP0Mask), SecondP2Mask), ThirdP0Mask), ThirdP1Mask), ThirdP2Mask);
			//如果全是0直接全部赋0
			if (_mm_testc_si128(_mm_adds_epi8(SurroundingMaskFlag, one_128_8), one_128_8) == true) {
				_mm_storeu_ps(LinePX + X + 0, zerof);
				_mm_storeu_ps(LinePX + X + 4, zerof);
				_mm_storeu_ps(LinePY + X + 0, zerof);
				_mm_storeu_ps(LinePY + X + 4, zerof);
				continue;
			}
			else if (is_first_8bytes_all_ones(SurroundingMaskFlag) == true) {
				__m128i FirstP0 = _mm_loadl_epi64((__m128i *)(First + X));
				__m128i FirstP1 = _mm_loadl_epi64((__m128i *)(First + X + 1));
				__m128i FirstP2 = _mm_loadl_epi64((__m128i *)(First + X + 2));
				__m128i SecondP0 = _mm_loadl_epi64((__m128i *)(Second + X));
				__m128i SecondP2 = _mm_loadl_epi64((__m128i *)(Second + X + 2));
				__m128i ThirdP0 = _mm_loadl_epi64((__m128i *)(Third + X));
				__m128i ThirdP1 = _mm_loadl_epi64((__m128i *)(Third + X + 1));
				__m128i ThirdP2 = _mm_loadl_epi64((__m128i *)(Third + X + 2));
				//
				__m128i LowX1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, ThirdP0), one);
				__m128i LowX2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(SecondP0, SecondP2), _mm_set1_epi16(2 | (-2 << 8)));
				__m128i LowX3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP2, ThirdP2), fuone);
				__m128i LowY1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, FirstP2), one);
				__m128i LowY2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP1, ThirdP1), _mm_set1_epi16(2 | (-2 << 8)));
				__m128i LowY3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, ThirdP2), fuone);
				//
				__m128i LowX = _mm_add_epi16(_mm_add_epi16(LowX1, LowX2), LowX3);
				__m128i LowY = _mm_add_epi16(_mm_add_epi16(LowY1, LowY2), LowY3);
				__m128i LowXY = _mm_unpacklo_epi16(LowX, LowY);
				__m128i HighXY = _mm_unpackhi_epi16(LowX, LowY);
				__m128i MagLI = _mm_madd_epi16(LowXY, LowXY);
				__m128i MagHI = _mm_madd_epi16(HighXY, HighXY);
				__m128 InvMagL = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagLI));
				__m128 InvMagH = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagHI));
				__m128 FlagL = _mm_cmpge_ps(InvMagL, InvMinC);
				__m128 FlagH = _mm_cmpge_ps(InvMagH, InvMinC);
				//
				_mm_storeu_ps(LinePX + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowX)), InvMagL), _mm_setzero_ps(), FlagL));
				_mm_storeu_ps(LinePX + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowX, 8))), InvMagH), _mm_setzero_ps(), FlagH));
				_mm_storeu_ps(LinePY + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowY)), InvMagL), _mm_setzero_ps(), FlagL));
				_mm_storeu_ps(LinePY + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowY, 8))), InvMagH), _mm_setzero_ps(), FlagH));
				continue;
			}
			else {
				//
				__m128i FirstP0 = _mm_loadl_epi64((__m128i *)(First + X));
				__m128i FirstP1 = _mm_loadl_epi64((__m128i *)(First + X + 1));
				__m128i FirstP2 = _mm_loadl_epi64((__m128i *)(First + X + 2));
				__m128i SecondP0 = _mm_loadl_epi64((__m128i *)(Second + X));
				__m128i SecondP2 = _mm_loadl_epi64((__m128i *)(Second + X + 2));
				__m128i ThirdP0 = _mm_loadl_epi64((__m128i *)(Third + X));
				__m128i ThirdP1 = _mm_loadl_epi64((__m128i *)(Third + X + 1));
				__m128i ThirdP2 = _mm_loadl_epi64((__m128i *)(Third + X + 2));
				__m128i LowX1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, ThirdP0), one);
				__m128i LowX2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(SecondP0, SecondP2), _mm_set1_epi16(2 | (-2 << 8)));
				__m128i LowX3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP2, ThirdP2), fuone);
				__m128i LowY1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, FirstP2), one);
				__m128i LowY2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP1, ThirdP1), _mm_set1_epi16(2 | (-2 << 8)));
				__m128i LowY3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, ThirdP2), fuone);
				//
				__m128i LowX = _mm_add_epi16(_mm_add_epi16(LowX1, LowX2), LowX3);
				__m128i LowY = _mm_add_epi16(_mm_add_epi16(LowY1, LowY2), LowY3);
				__m128i LowXY = _mm_unpacklo_epi16(LowX, LowY);
				__m128i HighXY = _mm_unpackhi_epi16(LowX, LowY);
				//
				__m128i MagLI = _mm_madd_epi16(LowXY, LowXY);
				__m128i MagHI = _mm_madd_epi16(HighXY, HighXY);
				__m128 InvMagL = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagLI));	//	会不会溢出呢
				__m128 InvMagH = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagHI));
				//	如果小于最小对比度，则把对应的值赋值为0
				__m128 FlagL = _mm_cmpge_ps(InvMagL, InvMinC);
				__m128 FlagH = _mm_cmpge_ps(InvMagH, InvMinC);
				// 【新版本】计算 X 和 Y 方向的梯度
				__m128 ResultX0 = _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowX)), InvMagL), _mm_setzero_ps(), FlagL);
				__m128 ResultX1 = _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowX, 8))), InvMagH), _mm_setzero_ps(), FlagH);
				__m128 ResultY0 = _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowY)), InvMagL), _mm_setzero_ps(), FlagL);
				__m128 ResultY1 = _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowY, 8))), InvMagH), _mm_setzero_ps(), FlagH);
				//
				__m128i temp = _mm_unpacklo_epi8(SurroundingMaskFlag, zero);
				__m128i Mask0 = _mm_unpacklo_epi16(temp, zero); // 0-3
				__m128i Mask1 = _mm_unpackhi_epi16(temp, zero); // 4-7
				//
				__m128 FlagX0_ = _mm_add_ps(_mm_cvtepi32_ps(_mm_cmpeq_epi32(Mask0, zero)), twof);
				__m128 FlagX1_ = _mm_add_ps(_mm_cvtepi32_ps(_mm_cmpeq_epi32(Mask1, zero)), twof);
				__m128 FlagX0 = _mm_cmpge_ps(FlagX0_, onehalf);
				__m128 FlagX1 = _mm_cmpge_ps(FlagX1_, onehalf);
				//
				ResultX0 = _mm_blendv_ps(zerof, ResultX0, FlagX0);
				ResultX1 = _mm_blendv_ps(zerof, ResultX1, FlagX1);
				ResultY0 = _mm_blendv_ps(zerof, ResultY0, FlagX0);
				ResultY1 = _mm_blendv_ps(zerof, ResultY1, FlagX1);
				_mm_storeu_ps(LinePX + X + 0, ResultX0);
				_mm_storeu_ps(LinePX + X + 4, ResultX1);
				_mm_storeu_ps(LinePY + X + 0, ResultY0);
				_mm_storeu_ps(LinePY + X + 4, ResultY1);
			}
		}
		//
		for (; X < Width; X++)
		{
			if (FirstMask[X] == 0 ||
				FirstMask[X + 1] == 0 ||
				FirstMask[X + 2] == 0 ||
				SecondMask[X] == 0 ||
				SecondMask[X + 2] == 0 ||
				ThirdMask[X] == 0 ||
				ThirdMask[X + 1] == 0 ||
				ThirdMask[X + 2] == 0) {
				//
				LinePX[X] = 0;
				LinePY[X] = 0;
				continue;
			}
			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			float Mag = sqrtf(DeriX * DeriX + DeriY * DeriY + 0.0f);
			if (Mag < MinContrast)
			{
				LinePX[X] = 0;
				LinePY[X] = 0;
			}
			else  //	归一化的梯度 
			{
				LinePX[X] = DeriX / Mag;
				LinePY[X] = DeriY / Mag;
			}
		}
	}
	std::free(RowCopy);
	std::free(RowCopyMask);
	return TM_STATUS_OK;
}







int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{

		int SrcW = Src.Width;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		float *GradientX_T = NSRT.GradientX, *GradientY_T = NSRT.GradientY;
		int *Offset = (int *)malloc(NSRT.PointAmount * sizeof(int));
		float *Threshold = (float *)malloc((NSRT.PointAmount / 4) * sizeof(float));
		if ((Offset == NULL) || (Threshold == NULL))
		{
			Status = TM_STATUS_NULLREFRENCE;
			//
			if (Offset != NULL)			std::free(Offset);
			if (Threshold != NULL)		std::free(Threshold);
			return Status;
		}
		//
		int Z = 0;
		//__m128i vSrcW = _mm_set1_epi32(SrcW);
		//for (; Z <= NSRT.PointAmount - 8; Z += 8) {
		//	// 加载8个 PosY 和 PosX（16位）
		//	__m128i y16 = _mm_loadu_si128((__m128i*)(PosY + Z)); // 8 x uint16_t
		//	__m128i x16 = _mm_loadu_si128((__m128i*)(PosX + Z));
		//	// 转换为 32位整数
		//	__m128i y_lo = _mm_unpacklo_epi16(y16, _mm_setzero_si128()); // 前4个
		//	__m128i y_hi = _mm_unpackhi_epi16(y16, _mm_setzero_si128()); // 后4个
		//	__m128i x_lo = _mm_unpacklo_epi16(x16, _mm_setzero_si128());
		//	__m128i x_hi = _mm_unpackhi_epi16(x16, _mm_setzero_si128());
		//	// 计算 PosY * SrcW
		//	__m128i ySrc_lo = _mm_mullo_epi32(y_lo, vSrcW);
		//	__m128i ySrc_hi = _mm_mullo_epi32(y_hi, vSrcW);
		//	// 加上 PosX
		//	__m128i offset_lo = _mm_add_epi32(ySrc_lo, x_lo);
		//	__m128i offset_hi = _mm_add_epi32(ySrc_hi, x_hi);
		//	// 存结果
		//	_mm_storeu_si128((__m128i*)(Offset + Z), offset_lo);
		//	_mm_storeu_si128((__m128i*)(Offset + Z + 4), offset_hi);
		//}
		for (; Z < NSRT.PointAmount; Z++) {
			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		//
		int PointAmount = (EndY - StartY + 1) * (EndX - StartX + 1);
		//
		//if ((EndX - StartX + 1) >= 8) {
		//	for (int Y = StartY; Y <= EndY; Y++)
		//	{
		//		int X = StartX;
		//		for (; X < EndX; X += 8)
		//		{
		//			float NGV0 = 0, NGV1 = 0, NGV2 = 0, NGV3 = 0, NGV = 0;
		//			float NGV4 = 0, NGV5 = 0, NGV6 = 0, NGV7 = 0;
		//			int SrcPos = Y * SrcW + X;
		//			TM_GetGreedinessThreshold_avx(Greediness, MinScore, NSRT.PointAmount, Threshold);   //_avx
		//			TM_GetEightPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric,
		//				NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3, NGV4, NGV5, NGV6, NGV7);
		//			//
		//			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = X + 0.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = X + 1.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = X + 2.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = X + 3.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			//
		//			if (NGV4 > MR.Score) { MR.Score = NGV4;	MR.Col = X + 4.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			if (NGV5 > MR.Score) { MR.Score = NGV5;	MR.Col = X + 5.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			if (NGV6 > MR.Score) { MR.Score = NGV6;	MR.Col = X + 6.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			if (NGV7 > MR.Score) { MR.Score = NGV7;	MR.Col = X + 7.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
		//			//
		//
		//		}
		//		for (; X <= EndX; X++)
		//		{
		//			int SrcPos = Y * SrcW + X;
		//			float NGV = 0;
		//			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
		//			if (NGV > MR.Score)
		//			{
		//				MR.Score = NGV;
		//				MR.Col = (float)X;
		//				MR.Row = (float)Y;
		//				MR.AngleIndex = AngleIndex;
		//				MR.ScaleRIndex = ScaleRIndex;
		//				MR.ScaleCIndex = ScaleCIndex;
		//			}
		//		}
		//	}
		//}
		//else 
		if ((EndX - StartX + 1) >= 4)		//	可以看成是5个4 + 5个1
		{
			for (int Y = StartY; Y <= EndY; Y++)
			{
				int X = StartX;
				for (; X <= EndX-3; X += 4)
				{
					float NGV0 = 0, NGV1 = 0, NGV2 = 0, NGV3 = 0, NGV = 0;
					int SrcPos = Y * SrcW + X;
					TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
					TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
				//
					if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = X + 0.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
					if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = X + 1.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
					if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = X + 2.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
					if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = X + 3.0f;	MR.Row = Y + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
				//
				}
				for (; X <= EndX; X++)
				{
					int SrcPos = Y * SrcW + X;
					float NGV = 0;
					TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
					if (NGV > MR.Score)
					{
						MR.Score = NGV;
						MR.Col = (float)X;
						MR.Row = (float)Y;
						MR.AngleIndex = AngleIndex;
						MR.ScaleRIndex = ScaleRIndex;
						MR.ScaleCIndex = ScaleCIndex;
					}
				}
			}
		}
		else
		{
			for (int Y = StartY; Y <= EndY; Y++)
			{
				for (int X = StartX; X <= EndX; X++)
				{
					int SrcPos = Y * SrcW + X;
					float NGV = 0;
					TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
					if (NGV > MR.Score)
					{
						MR.Score = NGV;
						MR.Col = (float)X;
						MR.Row = (float)Y;
						MR.AngleIndex = AngleIndex;
						MR.ScaleRIndex = ScaleRIndex;
						MR.ScaleCIndex = ScaleCIndex;
					}
				}
			}
		}
		//FreeMemory:
		if (Offset != NULL)			std::free(Offset);
		if (Threshold != NULL)	std::free(Threshold);
		return Status;
	}
}





int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR,
	vector<cv::Vec6f>& zhangyuanresults)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{

		int SrcW = Src.Width;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		float *GradientX_T = NSRT.GradientX, *GradientY_T = NSRT.GradientY;
		int *Offset = (int *)malloc(NSRT.PointAmount * sizeof(int));
		float *Threshold = (float *)malloc((NSRT.PointAmount / 4) * sizeof(float));
		if ((Offset == NULL) || (Threshold == NULL))
		{
			Status = TM_STATUS_NULLREFRENCE;
			//
			if (Offset != NULL)			std::free(Offset);
			if (Threshold != NULL)		std::free(Threshold);
			return Status;
		}

		//
		for (int Z = 0; Z < NSRT.PointAmount; Z++)
		{

			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		//
		int PointAmount = (EndY - StartY + 1) * (EndX - StartX + 1);
		//
		for (int Y = StartY; Y <= EndY; Y++)
		{
			for (int X = StartX; X <= EndX; X++)
			{
				int SrcPos = Y * SrcW + X;
				float NGV = 0;
				TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
				if (NGV > MR.Score)
				{
					MR.Score = NGV;
					MR.Col = (float)X;
					MR.Row = (float)Y;
					MR.AngleIndex = AngleIndex;
					MR.ScaleRIndex = ScaleRIndex;
					MR.ScaleCIndex = ScaleCIndex;
				}
				//
				if (NGV > MinScore) {
					zhangyuanresults.push_back({ NGV , (float)X ,(float)Y ,(float)AngleIndex ,(float)ScaleRIndex ,(float)ScaleRIndex });
                }	
			}
		}
		//FreeMemory:
		if (Offset != NULL)			std::free(Offset);
		if (Threshold != NULL)	std::free(Threshold);
		return Status;
	}
}






//	使用贪心算法一次性计算四个点的匹配值，调用前计算好阈值，以便提高速度
/*
GradX_S/GradY_S是当前层sobel算出的x方向和y方向梯度图
offset是NSRT.PointAmount所有模板特征点对应指针起点的位置，Offset的长度等于模板特征点数
GradX_T/GradY_T是NSRT.GradientX和NSRT.GradientY
*/
void PMAlignTool::TM_GetFourPointScore_Fast_Greed(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float *Threshold, float &Score0, float &Score1, float &Score2, float &Score3)
{
	Score0 = 0, Score1 = 0, Score2 = 0, Score3 = 0;
	float Sum0 = 0, Sum1 = 0, Sum2 = 0, Sum3 = 0;
	int StartIndex = 0;
	for (int Y = 0; Y < PointAmount / 4; Y++)		//	数据大于0，才需要做判断的
	{
		if (Threshold[Y] >= 0)
		{
			StartIndex = Y;
			break;
		}
	}
	__m128 Sum128 = _mm_setzero_ps();
	bool Flag = false;
	int Z = 0;
	//每次叠加进四个特征点的分
	for (int Index = 0; Z < PointAmount - 3; Z += 4, Index++)
	{
		//【读取Z开始连续4个模板特征点的梯度值】
		__m128 GradX_T_128 = _mm_loadu_ps(GradX_T + Z);
		__m128 GradY_T_128 = _mm_loadu_ps(GradY_T + Z);
		//【加载对应位置的实时图梯度】
		//因为要算的四点是横向连续四点，所以同一个模版点对应的位置也是连续四点
		//基于这个特性读入实时图特征点梯度
		//[1]待算分的四点分别相对于模版点[Z + 0] 的梯度
		__m128 GradX_S0_128 = _mm_loadu_ps(GradX_S + Offset[Z + 0] + SrcPos);       
		__m128 GradY_S0_128 = _mm_loadu_ps(GradY_S + Offset[Z + 0] + SrcPos);
		//[2]待算分的四点分别相对于模版点[Z + 1] 的梯度
		__m128 GradX_S1_128 = _mm_loadu_ps(GradX_S + Offset[Z + 1] + SrcPos);
		__m128 GradY_S1_128 = _mm_loadu_ps(GradY_S + Offset[Z + 1] + SrcPos);
		//[3]待算分的四点分别相对于模版点[Z + 2] 的梯度
		__m128 GradX_S2_128 = _mm_loadu_ps(GradX_S + Offset[Z + 2] + SrcPos);
		__m128 GradY_S2_128 = _mm_loadu_ps(GradY_S + Offset[Z + 2] + SrcPos);
		//[4]待算分的四点分别相对于模版点[Z + 3] 的梯度
		__m128 GradX_S3_128 = _mm_loadu_ps(GradX_S + Offset[Z + 3] + SrcPos);
		__m128 GradY_S3_128 = _mm_loadu_ps(GradY_S + Offset[Z + 3] + SrcPos);
		//	模板的梯度要拆解
		/*
		Dot0的四位分别是：GradX_S0[0]*GradX_T_128[0]+GradY_S0[0]*GradY_T_128[0]、
		                  GradX_S0[1]*GradX_T_128[0]+GradY_S0[1]*GradY_T_128[0]、
		                  GradX_S0[2]*GradX_T_128[0]+GradY_S0[2]*GradY_T_128[0]、
		                  GradX_S0[3]*GradX_T_128[0]+GradY_S0[3]*GradY_T_128[0]
		也就是：
           Dot0：   要算的4点分别相对于模版点[Z + 0] 的得分
		   Dot1：   要算的4点分别相对于模版点[Z + 1] 的得分
		   Dot2：   要算的4点分别相对于模版点[Z + 2] 的得分
		   Dot3：   要算的4点分别相对于模版点[Z + 3] 的得分
		*/
		__m128 Dot0 = _mm_add_ps(_mm_mul_ps(GradX_S0_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(0, 0, 0, 0))), _mm_mul_ps(GradY_S0_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(0, 0, 0, 0))));
		__m128 Dot1 = _mm_add_ps(_mm_mul_ps(GradX_S1_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(1, 1, 1, 1))), _mm_mul_ps(GradY_S1_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(1, 1, 1, 1))));
		__m128 Dot2 = _mm_add_ps(_mm_mul_ps(GradX_S2_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(2, 2, 2, 2))), _mm_mul_ps(GradY_S2_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(2, 2, 2, 2))));
		__m128 Dot3 = _mm_add_ps(_mm_mul_ps(GradX_S3_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(3, 3, 3, 3))), _mm_mul_ps(GradY_S3_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(3, 3, 3, 3))));
		/*
		叠加后就是
		Sum128：要算分的4点在当前4个模版点上的得分总和
		[点1得分和，点2得分和，点3得分和，点4得分和]
		*/
		if (Metric == TM_Metric_Ignore_Local_Polarity) {
			Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(_mm_abs_ps(Dot0), _mm_abs_ps(Dot1)), _mm_add_ps(_mm_abs_ps(Dot2), _mm_abs_ps(Dot3))));
		}
		else {
			Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(Dot0, Dot1), _mm_add_ps(Dot2, Dot3)));
		}
		/*
		将每个元素与 Threshold[Index] 进行比较，判断其是否小于该阈值
		如果全部小于，flag==true终止运算
		*/
		if (Index >= StartIndex)
		{
			if (Metric == TM_Metric_Ignore_Global_Polarity)				//	忽略全局的极性		ignore_global_polarity
			{
				if (_mm_movemask_ps(_mm_cmplt_ps(_mm_abs_ps(Sum128), _mm_set1_ps(Threshold[Index]))) == 15)
				{
					Flag = true;		//	说明他们不可能达到完美指定的得分值了
					break;
				}
			}
			else
			{
				if (_mm_movemask_ps(_mm_cmplt_ps(Sum128, _mm_set1_ps(Threshold[Index]))) == 15)
				{
					Flag = true;		//	说明他们不可能达到完美指定的得分值了
					break;
				}
			}
		}
	}
	//如果还没有终止运算，把剩余的点算完
	if (Flag == false)
	{
		for (; Z < PointAmount; Z++)
		{
			float GradX_T0 = GradX_T[Z], GradY_T0 = GradY_T[Z];
			float GradX_S0 = GradX_S[Offset[Z] + SrcPos + 0], GradY_S0 = GradY_S[Offset[Z] + SrcPos + 0];
			float GradX_S1 = GradX_S[Offset[Z] + SrcPos + 1], GradY_S1 = GradY_S[Offset[Z] + SrcPos + 1];
			float GradX_S2 = GradX_S[Offset[Z] + SrcPos + 2], GradY_S2 = GradY_S[Offset[Z] + SrcPos + 2];
			float GradX_S3 = GradX_S[Offset[Z] + SrcPos + 3], GradY_S3 = GradY_S[Offset[Z] + SrcPos + 3];

			float Dot0 = GradX_T0 * GradX_S0 + GradY_T0 * GradY_S0;
			float Dot1 = GradX_T0 * GradX_S1 + GradY_T0 * GradY_S1;
			float Dot2 = GradX_T0 * GradX_S2 + GradY_T0 * GradY_S2;
			float Dot3 = GradX_T0 * GradX_S3 + GradY_T0 * GradY_S3;
			if (Metric == TM_Metric_Ignore_Local_Polarity)			//	忽略局部的极性		ignore_local_polarity
			{
				Sum0 += TM_AbsF(Dot0);
				Sum1 += TM_AbsF(Dot1);
				Sum2 += TM_AbsF(Dot2);
				Sum3 += TM_AbsF(Dot3);
			}
			else
			{
				Sum0 += Dot0;
				Sum1 += Dot1;
				Sum2 += Dot2;
				Sum3 += Dot3;
			}
		}
		Sum0 += _mm_extract_pf(Sum128, 0);
		Sum1 += _mm_extract_pf(Sum128, 1);
		Sum2 += _mm_extract_pf(Sum128, 2);
		Sum3 += _mm_extract_pf(Sum128, 3);
		if (Metric == TM_Metric_Ignore_Global_Polarity)					//	忽略全局的极性		ignore_global_polarity
		{
			Score0 = TM_AbsF(Sum0) / PointAmount;
			Score1 = TM_AbsF(Sum1) / PointAmount;
			Score2 = TM_AbsF(Sum2) / PointAmount;
			Score3 = TM_AbsF(Sum3) / PointAmount;
		}
		else
		{
			Score0 = Sum0 / PointAmount;
			Score1 = Sum1 / PointAmount;
			Score2 = Sum2 / PointAmount;
			Score3 = Sum3 / PointAmount;
		}
		if ((Score0 < -1))	Score0 = 0;
		if ((Score1 < -1))	Score1 = 0;
		if ((Score2 < -1))	Score2 = 0;
		if ((Score3 < -1))	Score3 = 0;
	}
	else
	{
		if (Metric == TM_Metric_Use_Polarity)
			Score0 = Score1 = Score2 = Score3 = -1;
		else
			Score0 = Score1 = Score2 = Score3 = 0;
	}
}


#define _MM_SHUFFLE_AVX(fp7,fp6,fp5,fp4,fp3,fp2,fp1,fp0) (((fp7) << 14) |((fp6) << 12) | ((fp5) << 10) | ((fp4) << 8) |\
                                                               ((fp3) << 6) | ((fp2) << 4) | ((fp1) << 2) | ((fp0)))

void PMAlignTool::TM_GetEightPointScore_Fast_Greed(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, 
	float *GradX_T, float *GradY_T, int Metric, int PointAmount, float *Threshold,
	float &Score0, float &Score1, float &Score2, float &Score3,
	float &Score4, float &Score5, float &Score6, float &Score7)
{
	Score0 = 0, Score1 = 0, Score2 = 0, Score3 = 0, Score4 = 0, Score5 = 0, Score6 = 0, Score7 = 0;
	float Sum0 = 0, Sum1 = 0, Sum2 = 0, Sum3 = 0, Sum4 = 0, Sum5 = 0, Sum6 = 0, Sum7 = 0;
	int StartIndex = 0;
	for (int Y = 0; Y < PointAmount / 8; Y++)		//	数据大于0，才需要做判断的
	{
		if (Threshold[Y] >= 0)
		{
			StartIndex = Y;
			break;
		}
	}
	__m256 Sum256 = _mm256_setzero_ps();
	bool Flag = false;
	int Z = 0;
	//每次叠加进8个特征点的分
	for (int Index = 0; Z < PointAmount - 7; Z += 8, Index++)
	{
		//【读取Z开始连续8个模板特征点的梯度值】
		__m256 GradX_T_256 = _mm256_loadu_ps(GradX_T + Z);
		__m256 GradY_T_256 = _mm256_loadu_ps(GradY_T + Z);
		//【加载对应位置的实时图梯度】
		//因为要算分的8点是横向连续8点，所以它们对应的同一个模版点在sobel梯度图上对应的位置也是连续8点
		//基于这个特性读入实时图特征点梯度
		//[1]模版点[Z + 0] 分别相对于待算分的8点的梯度
		__m256 GradX_S0_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 0] + SrcPos);
		__m256 GradY_S0_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 0] + SrcPos);
		//[2]模版点[Z + 1] 分别相对于待算分的8点的梯度
		__m256 GradX_S1_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 1] + SrcPos);
		__m256 GradY_S1_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 1] + SrcPos);
		//[3]模版点[Z + 2] 分别相对于待算分的8点的梯度
		__m256 GradX_S2_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 2] + SrcPos);
		__m256 GradY_S2_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 2] + SrcPos);
		//[4]模版点[Z + 3] 分别相对于待算分的8点的梯度
		__m256 GradX_S3_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 3] + SrcPos);
		__m256 GradY_S3_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 3] + SrcPos);
		//[5]模版点[Z + 4] 分别相对于待算分的8点的梯度
		__m256 GradX_S4_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 4] + SrcPos);
		__m256 GradY_S4_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 4] + SrcPos);
		//[6]模版点[Z + 5] 分别相对于待算分的8点的梯度
		__m256 GradX_S5_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 5] + SrcPos);
		__m256 GradY_S5_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 5] + SrcPos);
		//[7]模版点[Z + 6] 分别相对于待算分的8点的梯度
		__m256 GradX_S6_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 6] + SrcPos);
		__m256 GradY_S6_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 6] + SrcPos);
		//[8]模版点[Z + 7] 分别相对于待算分的8点的梯度
		__m256 GradX_S7_256 = _mm256_loadu_ps(GradX_S + Offset[Z + 7] + SrcPos);
		__m256 GradY_S7_256 = _mm256_loadu_ps(GradY_S + Offset[Z + 7] + SrcPos);
		//	模板的梯度要拆解
		/*
		Dot0的8位分别是： GradX_S0[0]*GradX_T_128[0]+GradY_S0[0]*GradY_T_128[0]、
						  GradX_S0[1]*GradX_T_128[0]+GradY_S0[1]*GradY_T_128[0]、
						  GradX_S0[2]*GradX_T_128[0]+GradY_S0[2]*GradY_T_128[0]、
						  GradX_S0[3]*GradX_T_128[0]+GradY_S0[3]*GradY_T_128[0]、
						  GradX_S0[4]*GradX_T_128[0]+GradY_S0[4]*GradY_T_128[0]、
						  GradX_S0[5]*GradX_T_128[0]+GradY_S0[5]*GradY_T_128[0]、
						  GradX_S0[6]*GradX_T_128[0]+GradY_S0[6]*GradY_T_128[0]、
						  GradX_S0[7]*GradX_T_128[0]+GradY_S0[7]*GradY_T_128[0]
		也就是：
		   Dot0：   要算的8点分别相对于模版点[Z + 0] 的得分
		   Dot1：   要算的8点分别相对于模版点[Z + 1] 的得分
		   Dot2：   要算的8点分别相对于模版点[Z + 2] 的得分
		   Dot3：   要算的8点分别相对于模版点[Z + 3] 的得分
		   Dot4：   要算的8点分别相对于模版点[Z + 4] 的得分
		   Dot5：   要算的8点分别相对于模版点[Z + 5] 的得分
		   Dot6：   要算的8点分别相对于模版点[Z + 6] 的得分
		   Dot7：   要算的8点分别相对于模版点[Z + 7] 的得分
		*/
		__m256 Dot0 = _mm256_add_ps(_mm256_mul_ps(GradX_S0_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(0, 0, 0, 0, 0, 0, 0, 0))), _mm256_mul_ps(GradY_S0_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(0, 0, 0, 0, 0, 0, 0, 0))));
		__m256 Dot1 = _mm256_add_ps(_mm256_mul_ps(GradX_S1_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(1, 1, 1, 1, 1, 1, 1, 1))), _mm256_mul_ps(GradY_S1_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(1, 1, 1, 1, 1, 1, 1, 1))));
		__m256 Dot2 = _mm256_add_ps(_mm256_mul_ps(GradX_S2_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(2, 2, 2, 2, 2, 2, 2, 2))), _mm256_mul_ps(GradY_S2_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(2, 2, 2, 2, 2, 2, 2, 2))));
		__m256 Dot3 = _mm256_add_ps(_mm256_mul_ps(GradX_S3_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(3, 3, 3, 3, 3, 3, 3, 3))), _mm256_mul_ps(GradY_S3_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(3, 3, 3, 3, 3, 3, 3, 3))));
		__m256 Dot4 = _mm256_add_ps(_mm256_mul_ps(GradX_S4_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(4, 4, 4, 4, 4, 4, 4, 4))), _mm256_mul_ps(GradY_S4_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(4, 4, 4, 4, 4, 4, 4, 4))));
		__m256 Dot5 = _mm256_add_ps(_mm256_mul_ps(GradX_S5_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(5, 5, 5, 5, 5, 5, 5, 5))), _mm256_mul_ps(GradY_S5_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(5, 5, 5, 5, 5, 5, 5, 5))));
		__m256 Dot6 = _mm256_add_ps(_mm256_mul_ps(GradX_S6_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(6, 6, 6, 6, 6, 6, 6, 6))), _mm256_mul_ps(GradY_S6_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(6, 6, 6, 6, 6, 6, 6, 6))));
		__m256 Dot7 = _mm256_add_ps(_mm256_mul_ps(GradX_S7_256, _mm256_shuffle_ps(GradX_T_256, GradX_T_256, _MM_SHUFFLE_AVX(7, 7, 7, 7, 7, 7, 7, 7))), _mm256_mul_ps(GradY_S7_256, _mm256_shuffle_ps(GradY_T_256, GradY_T_256, _MM_SHUFFLE_AVX(7, 7, 7, 7, 7, 7, 7, 7))));
		/*
		叠加后就是
		Sum256：要算分的8点在当前8个模版点上的得分总和
		[点1得分和，点2得分和，点3得分和，点4得分和,点5得分和，点6得分和，点7得分和，点8得分和]
		*/
		if (Metric == TM_Metric_Ignore_Local_Polarity) {
			Sum256 = _mm256_add_ps(Sum256,
				_mm256_add_ps(_mm256_add_ps(_mm256_add_ps(_mm256_abs_ps(Dot0), _mm256_abs_ps(Dot1)), _mm256_add_ps(_mm256_abs_ps(Dot2), _mm256_abs_ps(Dot3)))
			, _mm256_add_ps(_mm256_add_ps(_mm256_abs_ps(Dot4), _mm256_abs_ps(Dot5)), _mm256_add_ps(_mm256_abs_ps(Dot6), _mm256_abs_ps(Dot7)))));
		}
		else {
			Sum256 = _mm256_add_ps(Sum256, _mm256_add_ps( _mm256_add_ps(_mm256_add_ps(Dot0, Dot1), _mm256_add_ps(Dot2, Dot3)),
				_mm256_add_ps(_mm256_add_ps(Dot4, Dot5), _mm256_add_ps(Dot6, Dot7))));
		}
		/*
		将每个元素与 Threshold[Index] 进行比较，判断其是否小于该阈值
		如果全部小于，flag==true终止运算
		*/
		if (Index >= StartIndex)
		{
			if (Metric == TM_Metric_Ignore_Global_Polarity)				//	忽略全局的极性		ignore_global_polarity
			{
				if (_mm256_movemask_ps(_mm256_cmp_ps(Sum256, _mm256_set1_ps(Threshold[Index]), _CMP_LT_OQ))== 0xFF)    //_mm_set1_ps(Threshold[Index])
				{
					Flag = true;		//	说明他们不可能达到完美指定的得分值了
					break;
				}
			}
			else
			{
				if (_mm256_movemask_ps(_mm256_cmp_ps(Sum256, _mm256_set1_ps(Threshold[Index]), _CMP_LT_OQ)) == 0xFF)            //_mm_set1_ps(Threshold[Index])
				{
					Flag = true;		//	说明他们不可能达到完美指定的得分值了
					break;
				}
			}
		}
	}
	//如果还没有终止运算，把剩余的点算完
	if (Flag == false)
	{
		for (; Z < PointAmount; Z++)
		{
			float GradX_T0 = GradX_T[Z], GradY_T0 = GradY_T[Z];
			float GradX_S0 = GradX_S[Offset[Z] + SrcPos + 0], GradY_S0 = GradY_S[Offset[Z] + SrcPos + 0];
			float GradX_S1 = GradX_S[Offset[Z] + SrcPos + 1], GradY_S1 = GradY_S[Offset[Z] + SrcPos + 1];
			float GradX_S2 = GradX_S[Offset[Z] + SrcPos + 2], GradY_S2 = GradY_S[Offset[Z] + SrcPos + 2];
			float GradX_S3 = GradX_S[Offset[Z] + SrcPos + 3], GradY_S3 = GradY_S[Offset[Z] + SrcPos + 3];
			float GradX_S4 = GradX_S[Offset[Z] + SrcPos + 4], GradY_S4 = GradY_S[Offset[Z] + SrcPos + 4];
			float GradX_S5 = GradX_S[Offset[Z] + SrcPos + 5], GradY_S5 = GradY_S[Offset[Z] + SrcPos + 5];
			float GradX_S6 = GradX_S[Offset[Z] + SrcPos + 6], GradY_S6 = GradY_S[Offset[Z] + SrcPos + 6];
			float GradX_S7 = GradX_S[Offset[Z] + SrcPos + 7], GradY_S7 = GradY_S[Offset[Z] + SrcPos + 7];

			float Dot0 = GradX_T0 * GradX_S0 + GradY_T0 * GradY_S0;
			float Dot1 = GradX_T0 * GradX_S1 + GradY_T0 * GradY_S1;
			float Dot2 = GradX_T0 * GradX_S2 + GradY_T0 * GradY_S2;
			float Dot3 = GradX_T0 * GradX_S3 + GradY_T0 * GradY_S3;
			float Dot4 = GradX_T0 * GradX_S4 + GradY_T0 * GradY_S4;
			float Dot5 = GradX_T0 * GradX_S5 + GradY_T0 * GradY_S5;
			float Dot6 = GradX_T0 * GradX_S6 + GradY_T0 * GradY_S6;
			float Dot7 = GradX_T0 * GradX_S7 + GradY_T0 * GradY_S7;
			if (Metric == TM_Metric_Ignore_Local_Polarity)			//	忽略局部的极性		ignore_local_polarity
			{
				Sum0 += TM_AbsF(Dot0);
				Sum1 += TM_AbsF(Dot1);
				Sum2 += TM_AbsF(Dot2);
				Sum3 += TM_AbsF(Dot3);
				Sum4 += TM_AbsF(Dot4);
				Sum5 += TM_AbsF(Dot5);
				Sum6 += TM_AbsF(Dot6);
				Sum7 += TM_AbsF(Dot7);
			}
			else
			{
				Sum0 += Dot0;
				Sum1 += Dot1;
				Sum2 += Dot2;
				Sum3 += Dot3;
				Sum4 += Dot4;
				Sum5 += Dot5;
				Sum6 += Dot6;
				Sum7 += Dot7;
			}
		}
		float data[8];
		_mm256_storeu_ps(data, Sum256);
		Sum0 += data[0];
		Sum1 += data[1];
		Sum2 += data[2];
		Sum3 += data[3];
		Sum4 += data[4];
		Sum5 += data[5];
		Sum6 += data[6];
		Sum7 += data[7];
		if (Metric == TM_Metric_Ignore_Global_Polarity)					//	忽略全局的极性		ignore_global_polarity
		{
			Score0 = TM_AbsF(Sum0) / PointAmount;
			Score1 = TM_AbsF(Sum1) / PointAmount;
			Score2 = TM_AbsF(Sum2) / PointAmount;
			Score3 = TM_AbsF(Sum3) / PointAmount;
			Score4 = TM_AbsF(Sum4) / PointAmount;
			Score5 = TM_AbsF(Sum5) / PointAmount;
			Score6 = TM_AbsF(Sum6) / PointAmount;
			Score7 = TM_AbsF(Sum7) / PointAmount;
		}
		else
		{
			Score0 = Sum0 / PointAmount;
			Score1 = Sum1 / PointAmount;
			Score2 = Sum2 / PointAmount;
			Score3 = Sum3 / PointAmount;
			Score4 = Sum4/ PointAmount;
			Score5 = Sum5 / PointAmount;
			Score6 = Sum6 / PointAmount;
			Score7 = Sum7 / PointAmount;
		}
		if ((Score0 < -1))	Score0 = 0;
		if ((Score1 < -1))	Score1 = 0;
		if ((Score2 < -1))	Score2 = 0;
		if ((Score3 < -1))	Score3 = 0;
		if ((Score4 < -1))	Score4 = 0;
		if ((Score5 < -1))	Score5 = 0;
		if ((Score6 < -1))	Score6 = 0;
		if ((Score7 < -1))	Score7 = 0;
	}
	else
	{
		if (Metric == TM_Metric_Use_Polarity) {
			Score0 = Score1 = Score2 = Score3 = Score4 = Score5 = Score6 = Score7 = -1;
		}
		else {
			Score0 = Score1 = Score2 = Score3 = Score4 = Score5 = Score6 = Score7 = 0;
		}
	}
}






/// 不考虑中间过程的计算单点的归一化梯度的得分值
void PMAlignTool::TM_GetSinglePointScore_Fast(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float &Score)
{
	Score = 0;
	float Sum = 0;
	float InvSampleAmount = 1.0f / PointAmount;
	
	//
	int Z = 0;

	//////[实现1]sse实现

	__m128 Sum128 = _mm_setzero_ps();
	for (; Z < PointAmount-3; Z += 4)
	{
		__m128 GradX_S_128 = _mm_setr_ps(GradX_S[Offset[Z] + SrcPos], GradX_S[Offset[Z + 1] + SrcPos], GradX_S[Offset[Z + 2] + SrcPos], GradX_S[Offset[Z + 3] + SrcPos]);
		__m128 GradY_S_128 = _mm_setr_ps(GradY_S[Offset[Z] + SrcPos], GradY_S[Offset[Z + 1] + SrcPos], GradY_S[Offset[Z + 2] + SrcPos], GradY_S[Offset[Z + 3] + SrcPos]);
		__m128 GradX_T_128 = _mm_loadu_ps(GradX_T + Z);
		__m128 GradY_T_128 = _mm_loadu_ps(GradY_T + Z);
		__m128 Sum = _mm_add_ps(_mm_mul_ps(GradX_S_128, GradX_T_128), _mm_mul_ps(GradY_S_128, GradY_T_128));
		if (Metric == TM_Metric_Ignore_Local_Polarity) {
			Sum128 = _mm_add_ps(Sum128, _mm_abs_ps(Sum));
		}
		else {
			Sum128 = _mm_add_ps(Sum128, Sum);
		}
	}
	////	因为模板和原图的梯度都是归一化的值，所有分母为1，无需进行除法了
	for (; Z < PointAmount; Z++)
	{
		float Dot = GradX_S[Offset[Z] + SrcPos] * GradX_T[Z] + GradY_S[Offset[Z] + SrcPos] * GradY_T[Z];;
		if (Metric == TM_Metric_Ignore_Local_Polarity) {
			Sum += TM_AbsF(Dot);
		}
		else {
			Sum += Dot;
		}
	}
	Sum += _mm_hsum_ps(Sum128);
	if (Metric == TM_Metric_Ignore_Global_Polarity) {
		Score = TM_AbsF(Sum) * InvSampleAmount;
	}
	else {
		Score = Sum * InvSampleAmount;
	}
	//是否有必要呢
	if ((Score < -1))	Score = 0;

	//////[实现2]avx实现

	//__m256 Sum256 = _mm256_setzero_ps();
	//for (; Z < PointAmount - 7; Z += 8)
	//{
	//	__m256 GradX_S_256 = _mm256_setr_ps(GradX_S[Offset[Z] + SrcPos], GradX_S[Offset[Z + 1] + SrcPos], GradX_S[Offset[Z + 2] + SrcPos], GradX_S[Offset[Z + 3] + SrcPos]
	//		, GradX_S[Offset[Z + 4] + SrcPos], GradX_S[Offset[Z + 5] + SrcPos], GradX_S[Offset[Z + 6] + SrcPos], GradX_S[Offset[Z + 7] + SrcPos]);
	//	__m256 GradY_S_256 = _mm256_setr_ps(GradY_S[Offset[Z] + SrcPos], GradY_S[Offset[Z + 1] + SrcPos], GradY_S[Offset[Z + 2] + SrcPos], GradY_S[Offset[Z + 3] + SrcPos]
	//		, GradY_S[Offset[Z + 4] + SrcPos], GradY_S[Offset[Z + 5] + SrcPos], GradY_S[Offset[Z + 6] + SrcPos], GradY_S[Offset[Z + 7] + SrcPos]);
	//	__m256 GradX_T_256 = _mm256_loadu_ps(GradX_T + Z);
	//	__m256 GradY_T_256 = _mm256_loadu_ps(GradY_T + Z);
	//	__m256 Sum = _mm256_add_ps(_mm256_mul_ps(GradX_S_256, GradX_T_256), _mm256_mul_ps(GradY_S_256, GradY_T_256));
	//	if (Metric == TM_Metric_Ignore_Local_Polarity) {
	//		Sum256 = _mm256_add_ps(Sum256, _mm256_abs_ps(Sum));
	//	}
	//	else {
	//		Sum256 = _mm256_add_ps(Sum256, Sum);
	//	}
	//}
	//////	因为模板和原图的梯度都是归一化的值，所有分母为1，无需进行除法了
	//for (; Z < PointAmount; Z++)
	//{
	//	float Dot = GradX_S[Offset[Z] + SrcPos] * GradX_T[Z] + GradY_S[Offset[Z] + SrcPos] * GradY_T[Z];;
	//	if (Metric == TM_Metric_Ignore_Local_Polarity) {
	//		Sum += TM_AbsF(Dot);
	//	}
	//	else {
	//		Sum += Dot;
	//	}
	//}
	//Sum += _mm256_hsum_ps(Sum256);
	//if (Metric == TM_Metric_Ignore_Global_Polarity) {
	//	Score = TM_AbsF(Sum) * InvSampleAmount;
	//}
	//else {
	//	Score = Sum * InvSampleAmount;
	//}
	////	是否有必要呢
	//if ((Score < -1))	Score = 0;
}















std::vector<cv::Point2f> PMAlignTool::getRotatedRectVertices(cv::Point2f center, float width, float height, float angle) {
	std::vector<cv::Point2f> vertices(4);
	float rad = angle * CV_PI / 180.0; // 转换为弧度
	float cosA = std::cos(rad);
	float sinA = std::sin(rad);

	float halfW = width / 2.0;
	float halfH = height / 2.0;

	vertices[0] = center + cv::Point2f(-halfW * cosA - halfH * sinA, -halfW * sinA + halfH * cosA);
	vertices[1] = center + cv::Point2f(halfW * cosA - halfH * sinA, halfW * sinA + halfH * cosA);
	vertices[2] = center + cv::Point2f(halfW * cosA + halfH * sinA, halfW * sinA - halfH * cosA);
	vertices[3] = center + cv::Point2f(-halfW * cosA + halfH * sinA, -halfW * sinA - halfH * cosA);

	return vertices;
}

// 求多边形的交集面积
float PMAlignTool::computeIntersectionArea(const cv::RotatedRect& rect1, const cv::RotatedRect& rect2) {
	// 获取两个旋转矩形的顶点
	std::vector<cv::Point2f> vertices1, vertices2, intersection;
	vertices1 = points_RotatedRect(rect1);
	vertices2 = points_RotatedRect(rect2);

	// 计算交集
	cv::rotatedRectangleIntersection(rect1, rect2, intersection);

	// 如果有交集，计算多边形面积
	if (!intersection.empty()) {
		return std::fabs(cv::contourArea(intersection));
	}
	return 0.0f; // 无交集
}





float PMAlignTool::TM_GetOverlapRectangleArea(PointF C1, int W1, int H1, float A1, PointF C2, int W2, int H2, float A2)
{
	int Amount = 0;
	PointF P1[4], P2[4], P[20];				//	如果 P1和P2完全相同，执行TM_IntersectionPolygon后，返回的Amount为最大可能到16，可以通过修改TM_LineCross的判断条件改为>=解决
	TM_GetRotateRectanglePoint(C1, P1, W1, H1, A1);
	TM_GetRotateRectanglePoint(C2, P2, W2, H2, A2);
	TM_IntersectionPolygon(P1, P2, P, 4, 4, Amount);
	if (Amount != 0)
	{
		//	对结果顺时针排序
		TM_SortPolygon(P, Amount, true);
		return TM_GetPolygonArea(P, Amount);
	}
	else
	{
		return 0;
	}
}


float PMAlignTool::TM_GetOverlapRectangleArea(PointF P1[4],PointF P2[4])
{
	int Amount = 0;
	PointF  P[20];	
	TM_IntersectionPolygon(P1, P2, P, 4, 4, Amount);
	if (Amount != 0)
	{
		//	对结果顺时针排序
		TM_SortPolygon(P, Amount, true);
		return TM_GetPolygonArea(P, Amount);
	}
	else
	{
		return 0;
	}
}




/// 计算单点的得分
int PMAlignTool::TM_Shape_CalcPointScore(HBitmap Src, Shape_RotatedTemplate NSRT, int PointX, int PointY, float *GradX_S, float *GradY_S, int Metric, float &Score)
{
	int SrcW = Src.Width, SrcH = Src.Height;
	int TemplateW = NSRT.Width, TemplateH = NSRT.Height, PointAmount = NSRT.PointAmount;
	if ((PointX > SrcW - TemplateW) || (PointY > SrcH - TemplateH))	return TM_STATUS_INVALIDPARAMETER;	//	注意加上这判断

	if (NSRT.PointAmount == 0)
	{
		Score = 0;
	}
	else
	{
		float Sum = 0;
		float InvSampleAmount = 1.0f / PointAmount;
		float *GradX_T = NSRT.GradientX, *GradY_T = NSRT.GradientY;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		int Offset = PointY * SrcW + PointX;
		//
		__m128 Sum128 = _mm_setzero_ps();
		int Z = 0;
		////
		//for (int Z = 0; Z < PointAmount - 3; Z += 4){
		//	// 加载 GradX_S 和 GradY_S 的数据
		//	__m128 GradX_S_128 = _mm_setr_ps(
		//		GradX_S[Offset + PosY[Z] * SrcW + PosX[Z]],
		//		GradX_S[Offset + PosY[Z + 1] * SrcW + PosX[Z + 1]],
		//		GradX_S[Offset + PosY[Z + 2] * SrcW + PosX[Z + 2]],
		//		GradX_S[Offset + PosY[Z + 3] * SrcW + PosX[Z + 3]]
		//	);
		//	__m128 GradY_S_128 = _mm_setr_ps(
		//		GradY_S[Offset + PosY[Z] * SrcW + PosX[Z]],
		//		GradY_S[Offset + PosY[Z + 1] * SrcW + PosX[Z + 1]],
		//		GradY_S[Offset + PosY[Z + 2] * SrcW + PosX[Z + 2]],
		//		GradY_S[Offset + PosY[Z + 3] * SrcW + PosX[Z + 3]]
		//	);
		//	// 加载 GradX_T 和 GradY_T 的数据
		//	__m128 GradX_T_128 = _mm_loadu_ps(GradX_T + Z);
		//	__m128 GradY_T_128 = _mm_loadu_ps(GradY_T + Z);
		//	// 计算 Dot Product
		//	__m128 Sum = _mm_add_ps(_mm_mul_ps(GradX_S_128, GradX_T_128),_mm_mul_ps(GradY_S_128, GradY_T_128)
		//	);
		//	// 计算绝对值或正常加法
		//	if (Metric == TM_Metric_Ignore_Local_Polarity){
		//		Sum = _mm_andnot_ps(_mm_set1_ps(-0.0f), Sum);  // 获取绝对值
		//	}
		//	// 累加结果
		//	Sum128 = _mm_add_ps(Sum128, Sum);
		//}
		////
		for (; Z < PointAmount; Z++)
		{
			int Index = Offset + PosY[Z] * SrcW + PosX[Z];
			float Dot = GradX_S[Index] * GradX_T[Z] + GradY_S[Index] * GradY_T[Z];
			if (Metric == TM_Metric_Ignore_Local_Polarity)
				Sum += TM_AbsF(Dot);
			else
				Sum += Dot;
		}
		////
		//Sum += _mm_hsum_ps(Sum128);
		////
		if (Metric == TM_Metric_Ignore_Global_Polarity)
			Score = TM_AbsF(Sum) * InvSampleAmount;
		else
			Score = Sum * InvSampleAmount;
		if ((Score < -1))	Score = 0;
	}
	return TM_STATUS_OK;
}










