#include"pch.h"
#include"PMAlignTool.h"



//int PMAlignTool::Find_Scaled_Shape_Model(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
//{
//
//	if (this->istraining == 1) {
//		return TM_STATUS_IsTraining;
//	}
//	if (this->ModelID == 0) {
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	//防冲突标志位
//	this->isrunning = 1;
//
//
//	//////zhangyuantest
//	start = static_cast<double>(cv::getTickCount());
//	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
//
//
//	HBitmap* Src = new HBitmap();
//	HBitmap* Mask = new HBitmap();
//	cv::Mat srcmat, srcmat_cut;
//	if (this->flagMask == 0) {
//		Src = Src1;
//	}
//	else {
//
//		int heightcut = this->maskrect.height;
//		int widthcut = this->maskrect.width;
//
//		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//		////【抠图】
//		//for (int r = 0; r < this->maskrect.height; r++) {
//		//	uchar* datamask = this->ImageMaskCut.ptr<uchar>(r);
//		//	//uchar* datasrc = srcmat.ptr<uchar>(r+ this->maskrect.y);
//		//	uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
//		//	//
//		//	uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
//		//	//
//		//	int c = 0;
//		//	for (; c < this->maskrect.width - 15; c += 16)
//		//	{
//		//		//[1]把字节数据读入并和相应的权重相乘
//		//		__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->maskrect.x + c));
//		//		__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(datamask + c));
//		//		//
//		//		if (_mm_testc_si128(_mm_adds_epi8(p1aL_mask, one_128_8), one_128_8) == true) {
//		//			_mm_storeu_si128((__m128i *)(datasrccut + c), zero);
//		//		}
//		//		else if (_mm_testc_si128(p1aL_mask, one_128_8) == true) {
//		//			_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
//		//		}
//		//		else {
//		//			//p1aL_mask为0时,对应位置为grayvaloutside
//		//			__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
//		//			__m128i p1aL_outside;
//		//			//
//		//			__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, zero), multiparam_lo_128_8);
//		//			__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
//		//			p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
//		//			//
//		//			__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
//		//			__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
//		//			__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
//		//			_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_result);
//		//		}
//		//	}
//		//	for (; c < this->maskrect.width; c++) {
//		//		if (datamask[c] == 0) {
//		//			datasrccut[c] = 0;
//		//		}
//		//		else {
//		//			datasrccut[c] = datasrc[c + (int)this->maskrect.x];
//		//		}
//		//	}
//		//}
//
//		//【不在这抠图】
//		for (int r = 0; r < heightcut; r++) {
//			uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
//			uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
//			//
//			int c = 0;
//			for (; c < widthcut - 15; c += 16)
//			{
//				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->offsetMaskCut_x + c));
//				_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
//			}
//			for (; c < widthcut; c++) {
//				datasrccut[c] = datasrc[c + (int)this->offsetMaskCut_x];
//			}
//		}
//
//		//
//		Src->Height = heightcut;
//		Src->Width = widthcut;
//		Src->Stride = srcmat_cut.step;
//		Src->Data = srcmat_cut.data;
//		//
//		Mask->Height = heightcut;
//		Mask->Width = widthcut;
//		Mask->Stride = srcmat_cut.step;
//		Mask->Data = this->ImageMaskCut.data;
//
//	}
//
//
//
//	//cv::Mat srcmat_(Src->Height, Src->Width, CV_8UC1, Src->Data, Src->Stride);
//	//cv::Mat maskmat_(Src->Height, Src->Width, CV_8UC1, Mask->Data, Src->Stride);
//
//	//
//	NumMatchesResult = this->NumMatches_run;
//	NumLevelsOut = this->NumLevels_run;
//
//	//zhangyuantest
//	//NumLevelsOut = 5;
//
//
//	//【1】整理参数
//	if (Src->Stride / Src->Width != 1) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ModelID == 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (NumMatchesResult < 0) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->MinScore_run < 0.00f) || (this->MinScore_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->Greediness_run < 0.00f) || (this->Greediness_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->MaxOverlap_run < 0.00f) || (this->MaxOverlap_run > 1.0f)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->ScaleMin_run < 0.1f)		this->ScaleMin_run = 0.1f;
//	if (this->ScaleMax_run > 10)			this->ScaleMax_run = 10;
//	//
//	Shape_Model NM = *(Shape_Model *)this->ModelID;
//	//
//	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}		//	比如原图旋转90度之类的
//	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
//	if (NumLevelsOut == 0)			NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据
//	//
//	if (this->AngleStart_run > NM.AngleStart + NM.AngleExtent) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}		//	起点角度大于模型的起点加搜索范围
//	if (this->AngleStart_run + this->AngleExtent_run < NM.AngleStart) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}		//	起点角度加搜索范围小于模型的起始角度
//	//
//	float AngleEnd_run = this->AngleStart_run + this->AngleExtent_run;
//	if (this->AngleStart_run < NM.AngleStart)					this->AngleStart_run = NM.AngleStart;
//	if (AngleEnd_run > NM.AngleStart + NM.AngleExtent) AngleEnd_run = NM.AngleStart + NM.AngleExtent;
//	this->AngleExtent_run = AngleEnd_run - this->AngleStart_run;
//	//
//	if (this->ScaleMin_run > NM.ScaleRMax) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}		//	起点角度大于模型的起点加搜索范围
//	if (this->ScaleMax_run < NM.ScaleRMin) {
//		this->isrunning = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}	//	起点角度加搜索范围小于模型的起始角度
//	//
//	if (this->ScaleMin_run < NM.ScaleRMin)					this->ScaleMin_run = NM.ScaleRMin;
//	if (this->ScaleMax_run > NM.ScaleRMax)					this->ScaleMax_run = NM.ScaleRMax;
//	//
//	int Status = TM_STATUS_OK;
//	//
//	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
//	float *TempScore = NULL, *LocalMax = NULL;
//	float *GradX_S = NULL, *GradY_S = NULL;
//	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
//	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
//	MatchResult *Cadidate = NULL, *CadidateT = NULL;
//	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
//	//zhangyuantest
//	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
//	//
//	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
//	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
//	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
//	{
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, this->NumLevels_run, true);
//			std::free(PyramidS);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	//	最底层的角度的搜索对应的索引范围（量化）
//	for (int X = 0; X < NM.Node[0].AngleAmount; X++) {
//		//zhangyuantest0929
//		if (TM_AbsF(this->AngleStart_run - NM.Node[0].Angle[X]) < 1e-10) {
//			SearchAngleIndex[0].Start = TM_Max(X, 0);
//			break;
//		}
//		else if (this->AngleStart_run < NM.Node[0].Angle[X]) {
//			SearchAngleIndex[0].Start = TM_Max(X - 1, 0);
//			break;
//		}
//
//		//原始版本
//		//if (this->AngleStart_run <= NM.Node[0].Angle[X]) {
//		//	SearchAngleIndex[0].Start = TM_Max(X - 1, 0);
//		//	break;
//		//}
//	}
//	for (int X = NM.Node[0].AngleAmount - 1; X >= 0; X--) {
//		if (TM_AbsF(this->AngleStart_run + this->AngleExtent_run - NM.Node[0].Angle[X]) < 1e-10) {
//			SearchAngleIndex[0].End = X;
//			break;
//		}
//		else if (this->AngleStart_run + this->AngleExtent_run > NM.Node[0].Angle[X]) {
//			SearchAngleIndex[0].End = X;
//			break;
//		}
//	}
//	//	其他层对应的搜索范围
//	for (int Y = 1; Y < NumLevelsOut; Y++) {
//		SearchAngleIndex[Y].Start = (SearchAngleIndex[Y - 1].Start) >> 1;
//		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--) {
//			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchAngleIndex[Y - 1].End])
//			{
//				SearchAngleIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
//				break;
//			}
//		}
//	}
//	//
//	for (int X = 0; X < NM.Node[0].ScaleRAmount; X++) {
//		if (this->ScaleMin_run <= NM.Node[0].ScaleR[X]) {
//			if (TM_AbsF(this->ScaleMin_run - NM.Node[0].ScaleR[X]) < 1e-10) {
//				SearchScaleRIndex[0].Start = TM_Max(X, 0);
//				break;
//			}
//			else
//			{
//				SearchScaleRIndex[0].Start = TM_Max(X - 1, 0);
//				break;
//			}
//		}
//	}
//	//
//	for (int X = NM.Node[0].ScaleRAmount - 1; X >= 0; X--) {
//		if (this->ScaleMax_run >= NM.Node[0].ScaleR[X]) {
//			SearchScaleRIndex[0].End = X;
//			break;
//		}
//	}
//	//	其他层对应的搜索范围
//	for (int Y = 1; Y < NumLevelsOut; Y++) {
//		SearchScaleRIndex[Y].Start = (SearchScaleRIndex[Y - 1].Start) >> 1;
//		for (int X = NM.Node[Y].ScaleRAmount - 1; X >= 0; X--) {
//			if (NM.Node[Y].ScaleR[X] <= NM.Node[Y - 1].ScaleR[SearchScaleRIndex[Y - 1].End]) {
//				SearchScaleRIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleRAmount - 1);
//				break;
//			}
//		}
//	}
//
//
//
//
//	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【2】在合适的最顶层金字塔做粗匹配
//	//【2.1】创建金字塔
//	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
//		//zhangyuantest
//	if (this->flagMask != 0) {
//		//有搜索区域
//		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
//	}
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)		std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	//【2.2】找到合适的起始搜索金字塔层数
//	int StartLevel = -1;
//	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
//	{
//		if (Flag != 0)	break;
//		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
//		{
//			int Index = Y * NM.Node[Z].ScaleRAmount;
//			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
//			{
//				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
//				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
//				if ((ValidW_T > 0) && (ValidH_T > 0))													//	旋转后的模板有可能大于原图的，所以要判断的
//				{
//					StartLevel = Z;
//					Flag = 1;
//					break;
//				}
//			}
//		}
//		if (StartLevel != -1)	break;
//	}
//	if (StartLevel == -1) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)		std::free(TempScore);
//		if (Cadidate != NULL)		std::free(Cadidate);
//		if (CadidateT != NULL)		std::free(CadidateT);
//		if (GradX_S != NULL)		std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//
//	//【2.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
//	if (NM.Pregeneration == 0)
//	{
//		//	这个旋转和缩放的数量是确定的
//		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1);
//		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//		if (NSRT == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)		std::free(TempScore);
//			if (Cadidate != NULL)		std::free(Cadidate);
//			if (CadidateT != NULL)		std::free(CadidateT);
//			if (GradX_S != NULL)		std::free(GradX_S);
//			if (GradY_S != NULL)		std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			this->isrunning = 0;
//			return Status;
//		}
//		//
//		for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
//		{
//			int Index = Y * NM.Node[StartLevel].ScaleRAmount;
//			for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
//			{
//				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
//				if (NM.Node[StartLevel].ScaleR[X] > 1.0f) {
//					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
//				}
//				else {
//					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Y], NM.Node[StartLevel].ScaleR[X], NM.Node[StartLevel].ScaleR[X], true, false, NSRT[Pos]);
//				}
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)		std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)			std::free(CadidateT);
//					if (GradX_S != NULL)			std::free(GradX_S);
//					if (GradY_S != NULL)			std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//
//				}
//				//	填充对应位置的一些辅助数据，以方便后续使用 + 
//				NM.Node[StartLevel].NSRT[Index + X].Left = NSRT[Pos].Left;
//				NM.Node[StartLevel].NSRT[Index + X].Top = NSRT[Pos].Top;
//				NM.Node[StartLevel].NSRT[Index + X].Width = NSRT[Pos].Width;
//				NM.Node[StartLevel].NSRT[Index + X].Height = NSRT[Pos].Height;
//				Pos++;
//			}
//		}
//	}
//
//
//	//【2.4】数据准备，开辟顶层金字塔匹配需要的内存
//	int MaxValidW_T = 0, MaxValidH_T = 0;
//	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
//	//
//	for (int Y = SearchAngleIndex[StartLevel].Start, Pos = 0; Y <= SearchAngleIndex[StartLevel].End; Y++)
//	{
//		int Index = Y * NM.Node[StartLevel].ScaleRAmount;
//		for (int X = SearchScaleRIndex[StartLevel].Start; X <= SearchScaleRIndex[StartLevel].End; X++)
//		{
//			Shape_RotatedTemplate RT;
//			if (NM.Pregeneration != 0)
//				RT = NM.Node[StartLevel].NSRT[Index + X];
//			else
//				RT = NSRT[Pos++];
//			//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
//			//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
//			if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
//			if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
//		}
//	}
//	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
//	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
//	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
//	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
//	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
//	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息
//
//	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
//	{
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		NumMatchesResult = 0;
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)			std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)			std::free(GradX_S);
//		if (GradY_S != NULL)			std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//
//
//
//
//
//	//【2.5】 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
//	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
//	//zhangyuantest
//	if (this->flagMask == 0) {
//		//无搜索区域
//		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);
//	}
//	else {
//		//有搜索区域
//		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);
//		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);
//
//	}
//
//
//
//
//
//	////////////zhangyuantest
//	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width *4);
//	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);
//
//
//
//	//【2.6】 计算顶层金字塔所有满足要求的匹配点
//	//	得分需要相应的衰减,这里使用指数衰减方式
//	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.95f);
//	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
//	int CadidateAmount = 0;
//	//	遍历顶层金字塔的需要处理的每个角度值
//	for (int YY = SearchAngleIndex[StartLevel].Start, Pos = 0; YY <= SearchAngleIndex[StartLevel].End; YY++)
//	{
//		int Index = YY * NM.Node[StartLevel].ScaleRAmount;
//		for (int XX = SearchScaleRIndex[StartLevel].Start; XX <= SearchScaleRIndex[StartLevel].End; XX++)
//		{
//			Shape_RotatedTemplate RT;
//			if (NM.Pregeneration != 0)
//				RT = NM.Node[StartLevel].NSRT[Index + XX];
//			else
//				RT = NSRT[Pos++];
//			int ValidW_T = SrcW_T - RT.Width + 1;
//			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
//			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
//			{
//				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
//				//Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, this->MinScore_run, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
//
//				Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
//
//
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)		std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)		std::free(CadidateT);
//					if (GradX_S != NULL)		std::free(GradX_S);
//					if (GradY_S != NULL)		std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//				}
//
//				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
//				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
//				if (Status != TM_STATUS_OK) {
//					//
//					NumMatchesResult = 0;
//					//
//					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//					if (LocalMax != NULL)		std::free(LocalMax);
//					if (TempScore != NULL)			std::free(TempScore);
//					if (Cadidate != NULL)			std::free(Cadidate);
//					if (CadidateT != NULL)			std::free(CadidateT);
//					if (GradX_S != NULL)			std::free(GradX_S);
//					if (GradY_S != NULL)			std::free(GradY_S);
//					if (PyramidS != NULL)
//					{
//						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//						std::free(PyramidS);
//					}
//					if (NSRT != NULL)
//					{
//						for (int Z = 0; Z < NSRT_Amount; Z++)
//						{
//							if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//							if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//							if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//							if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//						}
//						std::free(NSRT);
//					}
//					if (NSRT_List != NULL)	std::free(NSRT_List);
//
//					//if (SrcB.Data != NULL) free(SrcB.Data);
//					this->isrunning = 0;
//					return Status;
//				}
//
//				int CadidateAmountT = 0;
//				for (int Y = 0; Y < ValidH_T; Y++)
//				{
//					int Index = Y * ValidW_T;
//					for (int X = 0; X < ValidW_T; X++)
//					{
//						if (TempScore[Index + X] > NewMinScore && TempScore[Index + X] == LocalMax[Index + X])
//						{
//							CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
//							CadidateT[CadidateAmountT].AngleIndex = YY;						//	临时的角度值，大家都一样
//							CadidateT[CadidateAmountT].ScaleRIndex = XX;						//	临时的缩放值，大家都一样
//							CadidateT[CadidateAmountT].Col = (float)X;
//							CadidateT[CadidateAmountT].Row = (float)Y;
//							CadidateAmountT++;
//						}
//					}
//				}
//				if (CadidateAmountT > 0)
//				{
//					//	如果候选点的数量已经大于我们前面分配的最大候选点数量时，把内存适当增加
//					if (CadidateAmount + CadidateAmountT > MaxCadidateAmount)
//					{
//						//	每一次新增的候选点数量（CadidateAmountT）不可能大于MaxValidW_T * MaxValidH_T
//						MaxCadidateAmount = MaxCadidateAmount + MaxValidW_T * MaxValidH_T;
//						Cadidate = (MatchResult *)realloc(Cadidate, MaxCadidateAmount * sizeof(MatchResult));
//					}
//					//	把本次新增的候选点加入到队列中
//					memcpy(Cadidate + CadidateAmount, CadidateT, CadidateAmountT * sizeof(MatchResult));
//					CadidateAmount += CadidateAmountT;
//				}
//			}
//		}
//	}
//	//  整理匹配点，保留有效匹配点
//	if (CadidateAmount == 0)
//	{
//		NumMatchesResult = 0;									//	注意赋值
//		//
//		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//		if (LocalMax != NULL)		std::free(LocalMax);
//		if (TempScore != NULL)			std::free(TempScore);
//		if (Cadidate != NULL)			std::free(Cadidate);
//		if (CadidateT != NULL)			std::free(CadidateT);
//		if (GradX_S != NULL)			std::free(GradX_S);
//		if (GradY_S != NULL)		std::free(GradY_S);
//		if (PyramidS != NULL)
//		{
//			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//			std::free(PyramidS);
//		}
//		if (NSRT != NULL)
//		{
//			for (int Z = 0; Z < NSRT_Amount; Z++)
//			{
//				if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//				if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//				if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//				if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//			}
//			std::free(NSRT);
//		}
//		if (NSRT_List != NULL)	std::free(NSRT_List);
//
//		//if (SrcB.Data != NULL) free(SrcB.Data);
//		this->isrunning = 0;
//		return Status;
//	}
//	else
//	{
//		int ValidAmountT = 1;							//	第一个肯定是可以的
//		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//		for (int Y = 1; Y < CadidateAmount; Y++)
//		{
//			bool Flag = true;
//			for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
//			{
//				//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
//				if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
//				{
//					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
//					{
//						Flag = false;	//	找到了相同的数据了，可以退出了
//						break;
//					}
//				}
//			}
//			if (Flag == true)
//			{
//				Cadidate[ValidAmountT++] = Cadidate[Y];
//			}
//		}
//		CadidateAmount = ValidAmountT;
//	}
//
//
//
//
//	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//	////zhangyuantest
//	//vector<cv::Point2d> pppp;
//	//for (int Y = 0; Y < CadidateAmount; Y++) {
//	//	pppp.emplace_back(Cadidate[Y].Col, Cadidate[Y].Row);
//	//}
//
//
//
//
//	//【3】
//	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
//	for (int Z = StartLevel - 1; Z >= 0; Z--)				//	递增到金字塔的上一层
//	{
//		start = static_cast<double>(cv::getTickCount());
//
//
//
//		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
//		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
//		if (NM.Pregeneration == 0)
//		{
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) { std::free(NSRT_List);	NSRT_List = NULL; }
//			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
//			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)			std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
//			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
//			NSRT_Amount = 0;
//			for (int K = 0; K < CadidateAmount; K++)
//			{
//				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
//				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
//				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
//				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
//				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//				{
//					int Index = J * NM.Node[Z].ScaleRAmount;
//					for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//					{
//						if (NSRT_List[Index + I] == -1)					//	说明之前没有处理过这个角度
//						{
//							NSRT_List[Index + I] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)			std::free(TempScore);
//				if (Cadidate != NULL)			std::free(Cadidate);
//				if (CadidateT != NULL)			std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)			std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			for (int J = 0; J < NM.Node[Z].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = 0; I < NM.Node[Z].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						if (NM.Node[Z].ScaleR[I] > 1.0f) {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						}
//						else {
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						}
//						//
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)std::free(NSRT_List);
//
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}				//	记录相关数据
//						//
//						NM.Node[Z].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[Z].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[Z].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[Z].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//
//		////计算该层对应的量化角度值，无需计算响应表了，因为是局部计算
//
//
//		time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//
//
//
//		//zhangyuantest
//		if (this->flagMask == 0) {
//			//无搜索区域
//			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
//		}
//		else {
//			//有搜索区域
//			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);
//
//		}
//		//////////zhangyuantest
//		//cv::Mat GradX_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradX_S, PyramidS[Z].Width * 4);
//		//cv::Mat GradY_Smat(PyramidS[Z].Height, PyramidS[Z].Width, CV_32FC1, GradY_S, PyramidS[Z].Width * 4);
//
//
//		time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//
//
//
//
//		if (Status != TM_STATUS_OK) {
//			//
//			NumMatchesResult = 0;
//			//
//			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)			std::free(TempScore);
//			if (Cadidate != NULL)			std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//
//		}
//		//
//		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.9f);
//		int ValidAmount = 0;
//		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
//		{
//			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
//			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
//			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
//			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
//			int PosY = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
//			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
//
//			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
//			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
//			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
//			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
//			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
//			//
//			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
//			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
//			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
//			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
//			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
//			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
//			//	这里可以不用使用亚像素的角度和位置坐标
//			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
//			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
//			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
//			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
//			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
//			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
//			//
//			MatchResult MR;
//			MR.AngleIndex = MR.ScaleRIndex = 0;
//			MR.Col = MR.Row = MR.Score = 0.0f;
//			//	求所有角度范围和尺度范围内的最佳得分信息
//			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
//			{
//				int Index = J * NM.Node[Z].ScaleRAmount;
//				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
//				{
//					Shape_RotatedTemplate RT;
//					if (NM.Pregeneration != 0) {
//						RT = NM.Node[Z].NSRT[Index + I];
//					}
//					else {
//						RT = NSRT[NSRT_List[Index + I]];
//					}
//					//
//
//					//int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
//					//for (int Y = StartY; Y <= EndY; Y++){
//					//	if (Y >= 0) {
//					//		StartYY = Y;
//					//		break;
//					//	}
//					//}
//					//for (int Y = EndY; Y >= StartY; Y--) {
//					//	if ((Y + RT.Height) <= PyramidS[Z].Height) {
//					//		EndYY = Y;
//					//		break;
//					//	}
//					//}
//					//for (int X = StartX; X <= EndX; X++) {
//					//	if (X >= 0) {
//					//		StartXX = X;
//					//		break;
//					//	}
//					//}
//					//for (int X = EndX; X >= StartX; X--) {
//					//	if ((X + RT.Width) <= PyramidS[Z].Width) {
//					//		EndXX = X;
//					//		break;
//					//	}
//					//}
//					int StartYY = EndY >= 0 ? max(0, StartY) :-1;
//					int EndYY = StartY + RT.Height <= PyramidS[Z].Height? min(PyramidS[Z].Height- RT.Height, EndY):-1;
//					int StartXX = EndX>=0?max(0, StartX):-1;
//					int EndXX = StartX + RT.Width <= PyramidS[Z].Width? min(PyramidS[Z].Width - RT.Width, EndX):-1;
//					//
//					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
//					{
//						//zhangyuantest:重要函数
//						//Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
//						Status = TM_Shape_UpdateLocalMaxInfo_25(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)	std::free(LocalMax);
//							if (TempScore != NULL)		std::free(TempScore);
//							if (Cadidate != NULL)		std::free(Cadidate);
//							if (CadidateT != NULL)		std::free(CadidateT);
//							if (GradX_S != NULL)		std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//					}
//				}
//			}
//			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
//			{
//				Cadidate[ValidAmount++] = MR;
//			}
//		}
//		CadidateAmount = ValidAmount;
//
//
//
//		time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//		//整理匹配结果，保留有效匹配结果
//		if (CadidateAmount == 0)
//		{
//			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
//			//
//			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//			if (LocalMax != NULL)		std::free(LocalMax);
//			if (TempScore != NULL)		std::free(TempScore);
//			if (Cadidate != NULL)		std::free(Cadidate);
//			if (CadidateT != NULL)			std::free(CadidateT);
//			if (GradX_S != NULL)			std::free(GradX_S);
//			if (GradY_S != NULL)			std::free(GradY_S);
//			if (PyramidS != NULL)
//			{
//				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//				std::free(PyramidS);
//			}
//			if (NSRT != NULL)
//			{
//				for (int Z = 0; Z < NSRT_Amount; Z++)
//				{
//					if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//					if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//					if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//					if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//				}
//				std::free(NSRT);
//			}
//			if (NSRT_List != NULL)	std::free(NSRT_List);
//
//			//if (SrcB.Data != NULL) free(SrcB.Data);
//			this->isrunning = 0;
//			return Status;
//		}
//		else
//		{
//
//			int ValidAmountT = 1;							//	第一个肯定是可以的
//			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//
//
//			////zhangyuantest
//			//vector<cv::Point2d> pppp;
//			//for (int Y = 0; Y < CadidateAmount; Y++) {
//			//	pppp.emplace_back(Cadidate[Y].Col, Cadidate[Y].Row);
//			//}
//
//
//
//			//
//			for (int Y = 1; Y < CadidateAmount; Y++)
//			{
//				bool Flag = true;
//				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
//				{
//					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
//					{
//						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
//						{
//							Flag = false;	//	找到了相同的数据了，可以退出了
//							break;
//						}
//					}
//				}
//				if (Flag == true)
//				{
//					Cadidate[ValidAmountT++] = Cadidate[Y];
//				}
//			}
//			CadidateAmount = ValidAmountT;
//		}
//
//
//
//
//
//		time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//		start = static_cast<double>(cv::getTickCount());
//
//
//
//	}
//
//
//
//
//	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//	//【4】处理完成后再按照重叠程度进行一次非极大值抑制
//	if (CadidateAmount > 1)
//	{
//		int ValidAmountT = 1;
//		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
//		//	未旋转和缩放模板的有效边缘点的尺寸
//		int ContoursW = NM.Contours[0].Rect.Right - NM.Contours[0].Rect.Left + 1;
//		int ContoursH = NM.Contours[0].Rect.Bottom - NM.Contours[0].Rect.Top + 1;				//	未做任何旋转的模板尺寸
//
//
//
//
//
//
//
//
//		for (int Y = 1; Y < CadidateAmount; Y++)
//		{
//			bool Flag = true;
//			PointF Center1;
//			Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
//			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
//			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
//			float Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
//			float Scale1 = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
//			for (int X = 0; X < ValidAmountT; X++)
//			{
//				PointF Center2;
//				Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[X].ScaleRIndex];
//				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
//				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
//				float Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
//				float Scale2 = NM.Node[0].ScaleR[Cadidate[X].ScaleRIndex];
//				//	计算任意两个多边形的重叠面积
//				//	这里是做了简化的，没有用最小外接矩形计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
//				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
//				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * Scale1), (int)(ContoursH * Scale1), Angle1, Center2, (int)(ContoursW * Scale2), (int)(ContoursH * Scale2), Angle2);
//
//				////zhangyuantest
//				//float OverlapArea = 0;
//				//vector<cv::Point> intersectingRegion;
//				//cv::rotatedRectangleIntersection(cv::RotatedRect(cv::Point(Center1.X, Center1.Y), cv::Size(ContoursW * Scale1, ContoursH * Scale1), Angle1),
//				//	cv::RotatedRect(cv::Point(Center2.X, Center2.Y), cv::Size(ContoursW * Scale2, ContoursH * Scale2), Angle2), intersectingRegion);
//				//if (intersectingRegion.size()>0) {
//				//	OverlapArea = cv::contourArea(intersectingRegion);
//				//}
//
//
//				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
//				float UnionArea = ContoursW * ContoursH * Scale1 * Scale1 + ContoursW * ContoursH * Scale2 * Scale2 - OverlapArea;
//				if (OverlapArea > UnionArea * this->MaxOverlap_run)
//				{
//					Flag = false;
//					break;
//				}
//			}
//			if (Flag == true)
//			{
//				Cadidate[ValidAmountT++] = Cadidate[Y];
//			}
//		}
//		CadidateAmount = ValidAmountT;
//	}
//
//
//
//
//
//	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【5】整理匹配结果（像素级别）
//	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
//	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
//	for (int Y = 0; Y < NumMatchesResult; Y++)
//	{
//		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
//		Column[Y] = Cadidate[Y].Col;
//		Score[Y] = Cadidate[Y].Score;
//		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
//		Scale[Y] = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
//		//
//		if (Scale[Y] < this->ScaleMin_run) {
//			Scale[Y] = this->ScaleMin_run;
//		}
//		if (Scale[Y] > this->ScaleMax_run) {
//			Scale[Y] = this->ScaleMax_run;
//		}
//	}
//
//
//
//
//
//	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//
//
//	//【6】亚像素处理
//	if (this->SubPixel_run == true)		//	亚像素  this->SubPixel_run == true
//	{
//
//		if (NM.Pregeneration == 0)
//		{
//			//【预处理】
//			if (NSRT != NULL)
//			{
//				for (int K = 0; K < NSRT_Amount; K++)
//				{
//					if (NSRT[K].PosX != NULL) { std::free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
//					if (NSRT[K].PosY != NULL) { std::free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
//					if (NSRT[K].GradientX != NULL) { std::free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
//					if (NSRT[K].GradientY != NULL) { std::free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
//				}
//				std::free(NSRT);		NSRT = NULL;
//			}
//			if (NSRT_List != NULL) {
//				std::free(NSRT_List);
//				NSRT_List = NULL;
//			}
//			//【所有可能用到的模版索引】
//			NSRT_List = (int *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(int));
//			if (NSRT_List == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)		std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)		std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)		std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			memset(NSRT_List, 255, NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(int));
//			//
//			NSRT_Amount = 0;
//			for (int Y = 0; Y < NumMatchesResult; Y++)
//			{
//				int OldCol = int(Cadidate[Y].Col), OldRow = int(Cadidate[Y].Row);
//				int AngleIndex = Cadidate[Y].AngleIndex;
//				int ScaleRIndex = Cadidate[Y].ScaleRIndex;
//				////原始版本
//				//if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
//				//{
//				//	for (int X = -1; X <= 1; X++)
//				//	{
//				//		if (NSRT_List[(AngleIndex + X) * NM.Node[0].ScaleRAmount + ScaleRIndex] == -1)
//				//		{
//				//			NSRT_List[(AngleIndex + X) * NM.Node[0].ScaleRAmount + ScaleRIndex] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//				//			NSRT_Amount++;								//	数量加1 
//				//		}
//				//	}
//				//}
//				//if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
//				//{
//				//	for (int X = -1; X <= 1; X++)
//				//	{
//				//		if (NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex + X] == -1)
//				//		{
//				//			NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex + X] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//				//			NSRT_Amount++;								//	数量加1 
//				//		}
//				//	}
//				//}
//				//if (NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex] == -1)
//				//{
//				//	NSRT_List[AngleIndex * NM.Node[0].ScaleRAmount + ScaleRIndex] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//				//	NSRT_Amount++;								//	数量加1 
//				//}
//
//
//				//zhangyuantest
//				for (int X = -1; X <= 1; X++)
//				{
//					int AngleIndexnow = AngleIndex + X;
//					if ((AngleIndexnow < SearchAngleIndex[0].Start) || (AngleIndexnow > SearchAngleIndex[0].End)) {
//						continue;
//					}
//					for (int Y = -1; Y <= 1; Y++) {
//						int ScaleRIndexnow = ScaleRIndex + Y;
//						if ((ScaleRIndexnow < SearchScaleRIndex[0].Start) || (ScaleRIndexnow > SearchScaleRIndex[0].End)) {
//							continue;
//						}
//						else {
//							NSRT_List[AngleIndexnow * NM.Node[0].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
//							NSRT_Amount++;								//	数量加1 
//						}
//					}
//				}
//			}
//			//【所有可能用到的旋转缩放后的模版】
//			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
//			if (NSRT == NULL) {
//				Status = TM_STATUS_OUTOFMEMORY;
//				//
//				NumMatchesResult = 0;
//				//
//				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
//				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//				if (LocalMax != NULL)		std::free(LocalMax);
//				if (TempScore != NULL)		std::free(TempScore);
//				if (Cadidate != NULL)		std::free(Cadidate);
//				if (CadidateT != NULL)		std::free(CadidateT);
//				if (GradX_S != NULL)		std::free(GradX_S);
//				if (GradY_S != NULL)		std::free(GradY_S);
//				if (PyramidS != NULL)
//				{
//					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//					std::free(PyramidS);
//				}
//				if (NSRT != NULL)
//				{
//					for (int Z = 0; Z < NSRT_Amount; Z++)
//					{
//						if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//						if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//						if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//						if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//					}
//					std::free(NSRT);
//				}
//				if (NSRT_List != NULL)	std::free(NSRT_List);
//
//				//if (SrcB.Data != NULL) free(SrcB.Data);
//				this->isrunning = 0;
//				return Status;
//			}
//			for (int J = 0; J < NM.Node[0].AngleAmount; J++)
//			{
//				int Index = J * NM.Node[0].ScaleRAmount;
//				for (int I = 0; I < NM.Node[0].ScaleRAmount; I++)
//				{
//					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
//					{
//						//zhangyuantest
//						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//
//						/*if (NM.Node[0].ScaleR[I] > 1.0f)
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
//						else
//							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[J], NM.Node[0].ScaleR[I], NM.Node[0].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);*/
//						if (Status != TM_STATUS_OK) {
//							//
//							NumMatchesResult = 0;
//							//
//							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//							if (LocalMax != NULL)		std::free(LocalMax);
//							if (TempScore != NULL)			std::free(TempScore);
//							if (Cadidate != NULL)			std::free(Cadidate);
//							if (CadidateT != NULL)			std::free(CadidateT);
//							if (GradX_S != NULL)			std::free(GradX_S);
//							if (GradY_S != NULL)		std::free(GradY_S);
//							if (PyramidS != NULL)
//							{
//								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//								std::free(PyramidS);
//							}
//							if (NSRT != NULL)
//							{
//								for (int Z = 0; Z < NSRT_Amount; Z++)
//								{
//									if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//									if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//									if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//									if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//								}
//								std::free(NSRT);
//							}
//							if (NSRT_List != NULL)	std::free(NSRT_List);
//
//							//if (SrcB.Data != NULL) free(SrcB.Data);
//							this->isrunning = 0;
//							return Status;
//						}
//						NM.Node[0].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
//						NM.Node[0].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
//						NM.Node[0].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
//						NM.Node[0].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
//					}
//				}
//			}
//		}
//
//		for (int Y = 0; Y < NumMatchesResult; Y++)
//		{
//			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
//			if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
//			{
//				float Value0 = 0, Value1 = 0, Value2 = 0;
//				int Status0 = 0, Status1 = 0, Status2 = 0;
//				if (NM.Pregeneration == 0)
//				{
//					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
//					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 0) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
//					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex + 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
//				}
//				else
//				{
//					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
//					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 0) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
//					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex + 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
//				}
//				///[zhangyuantest]
//				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
//				{
//					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
//					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
//					{
//						if (TM_AbsF(Value0 - Max) < 1e-10)
//							Angle[Y] = NM.Node[0].Angle[AngleIndex - 1];
//						else
//							Angle[Y] = NM.Node[0].Angle[AngleIndex + 1];
//					}
//					else
//					{
//						TM_SubPixel1D(NM.Node[0].Angle[AngleIndex - 1], NM.Node[0].Angle[AngleIndex - 0], NM.Node[0].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
//					}
//				}
//			}
//			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
//			if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
//			{
//				float Value0 = 0, Value1 = 0, Value2 = 0;
//				int Status0 = 0, Status1 = 0, Status2 = 0;
//				if (NM.Pregeneration == 0)
//				{
//					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
//					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
//					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
//				}
//				else
//				{
//					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
//					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
//					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
//				}
//				///[zhangyuantest]
//				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
//				{
//					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
//					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
//					{
//						if (TM_AbsF(Value0 - Max) < 1e-10) {
//							Scale[Y] = NM.Node[0].ScaleR[ScaleRIndex - 1];
//						}
//						else {
//							Scale[Y] = NM.Node[0].ScaleR[ScaleRIndex + 1];
//						}
//					}
//					else
//					{
//						TM_SubPixel1D(NM.Node[0].ScaleR[ScaleRIndex - 1], NM.Node[0].ScaleR[ScaleRIndex - 0], NM.Node[0].ScaleR[ScaleRIndex + 1], Value0, Value1, Value2, Scale[Y]);
//					}
//				}
//			}
//
//			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
//			{
//				float NewCenterX = 0, NewCenterY = 0;
//				Shape_RotatedTemplate RT;
//				if (NM.Pregeneration == 0)
//				{
//					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
//				}
//				else
//				{
//					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex];
//				}
//				float Value[9];
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
//				TM_Shape_CalcPointScore(PyramidS[0], RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
//				//
//				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
//			}
//		}
//	}
//
//
//
//
//	time5 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//
//
//
//
//	//【7】返回最终匹配结果
//	for (int Y = 0; Y < NumMatchesResult; Y++)
//	{
//		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
//		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
//		//	旋转Angle角度并缩放Scale大小后的尺寸
//		float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[Y];
//		float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[Y];
//		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
//		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex;
//		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
//		Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + (Height - 1) * 0.5f;
//		Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + (Width - 1) * 0.5f;
//	}
//
//
//	for (int Y = 0; Y < NumMatchesResult; Y++) {
//		Row[Y] += this->offsetMaskCut_y;
//		Column[Y] += this->offsetMaskCut_x;
//		//
//		Row[Y] -= this->roi_comparetodilate.y;
//		Column[Y] -= this->roi_comparetodilate.x;
//		//
//		Row[Y] += 0.5;
//		Column[Y] += 0.5;
//	}
//
//
//
//
//
//	//vector<double> Row_3(NumMatchesResult);
//	//vector<double> Col_3(NumMatchesResult);
//	//for (int i = 0; i < NumMatchesResult; i++) {
//	//	Row_3[i] = Row[i];
//	//	Col_3[i] = Column[i];
//	//}
//
//
//	time6 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//
//
//
//
//	//FreeMemory:
//	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
//	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
//	if (LocalMax != NULL)		std::free(LocalMax);
//	if (TempScore != NULL)		std::free(TempScore);
//	if (Cadidate != NULL)		std::free(Cadidate);
//	if (CadidateT != NULL)		std::free(CadidateT);
//	if (GradX_S != NULL)		std::free(GradX_S);
//	if (GradY_S != NULL)		std::free(GradY_S);
//	if (PyramidS != NULL)
//	{
//		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
//		std::free(PyramidS);
//	}
//	if (NSRT != NULL)
//	{
//		for (int Z = 0; Z < NSRT_Amount; Z++)
//		{
//			if (NSRT[Z].PosX != NULL) { std::free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
//			if (NSRT[Z].PosY != NULL) { std::free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
//			if (NSRT[Z].GradientX != NULL) { std::free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
//			if (NSRT[Z].GradientY != NULL) { std::free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
//		}
//		std::free(NSRT);
//	}
//	if (NSRT_List != NULL)	std::free(NSRT_List);
//
//	//if (SrcB.Data != NULL) free(SrcB.Data);
//	this->isrunning = 0;
//	return Status;
//}




int PMAlignTool::Find_Scaled_Shape_Model(HBitmap *Src1, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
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
	HBitmap* Src = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat srcmat, srcmat_cut;
	if (this->flagMask == 0) {
		Src = Src1;
	}
	else {

		int heightcut = this->maskrect.height;
		int widthcut = this->maskrect.width;

		srcmat_cut = cv::Mat(heightcut, widthcut, CV_8UC1);

		//【不在这抠图】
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



	//cv::Mat srcmat_(Src->Height, Src->Width, CV_8UC1, Src->Data, Src->Stride);
	//cv::Mat maskmat_(Src->Height, Src->Width, CV_8UC1, Mask->Data, Src->Stride);

	//
	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_run;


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
	//
	if (this->AngleStart_run > NM.AngleStart + NM.AngleExtent) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度大于模型的起点加搜索范围
	if (this->AngleStart_run + this->AngleExtent_run < NM.AngleStart) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度
	//
	float AngleEnd_run = this->AngleStart_run + this->AngleExtent_run;
	if (this->AngleStart_run < NM.AngleStart)					this->AngleStart_run = NM.AngleStart;
	if (AngleEnd_run > NM.AngleStart + NM.AngleExtent) AngleEnd_run = NM.AngleStart + NM.AngleExtent;
	this->AngleExtent_run = AngleEnd_run - this->AngleStart_run;
	//
	if (this->ScaleMin_run > NM.ScaleRMax) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度大于模型的起点加搜索范围
	if (this->ScaleMax_run < NM.ScaleRMin) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度加搜索范围小于模型的起始角度
	//
	if (this->ScaleMin_run < NM.ScaleRMin)					this->ScaleMin_run = NM.ScaleRMin;
	if (this->ScaleMax_run > NM.ScaleRMax)					this->ScaleMax_run = NM.ScaleRMax;
	//
	int Status = TM_STATUS_OK;
	//
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;														//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	//
	StartEnd *SearchAngleIndex = (StartEnd *)calloc(3, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(3, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ( (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);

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








	//	最底层的角度的搜索对应的索引范围（量化）
	for (int X = 0; X < NM.Node[2].AngleAmount; X++) {
		//zhangyuantest0929
		if (TM_AbsF(this->AngleStart_run - NM.Node[2].Angle[X]) < 1e-10) {
			SearchAngleIndex[2].Start = TM_Max(X, 0);
			break;
		}
		else if (this->AngleStart_run < NM.Node[2].Angle[X]) {
			SearchAngleIndex[2].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	//
	for (int X = NM.Node[2].AngleAmount - 1; X >= 0; X--) {
		if (TM_AbsF(this->AngleStart_run + this->AngleExtent_run - NM.Node[2].Angle[X]) < 1e-10) {
			SearchAngleIndex[2].End = X;
			break;
		}
		else if (this->AngleStart_run + this->AngleExtent_run > NM.Node[2].Angle[X]) {
			SearchAngleIndex[2].End = X;
			break;
		}
	}
	//	
	for (int Y = 1; Y >= 0; Y--) {
		SearchAngleIndex[Y].Start = (SearchAngleIndex[Y + 1].Start) >> int(sqrt(int(this->GranularityTrain [Y]/ this->GranularityTrain[Y + 1])));
		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--) {
			if (NM.Node[Y].Angle[X] <= NM.Node[Y + 1].Angle[SearchAngleIndex[Y + 1].End])
			{
				SearchAngleIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
				break;
			}
		}
	}
	//
	for (int X = 0; X < NM.Node[2].ScaleRAmount; X++) {
		if (this->ScaleMin_run <= NM.Node[2].ScaleR[X]) {
			if (TM_AbsF(this->ScaleMin_run - NM.Node[2].ScaleR[X]) < 1e-10) {
				SearchScaleRIndex[2].Start = TM_Max(X, 0);
				break;
			}
			else
			{
				SearchScaleRIndex[2].Start = TM_Max(X - 1, 0);
				break;
			}
		}
	}
	//
	for (int X = NM.Node[2].ScaleRAmount - 1; X >= 0; X--) {
		if (this->ScaleMax_run >= NM.Node[2].ScaleR[X]) {
			SearchScaleRIndex[2].End = X;
			break;
		}
	}
	//	
	for (int Y = 1; Y >=0; Y--) {
		SearchScaleRIndex[Y].Start = (SearchScaleRIndex[Y + 1].Start) >>   int(sqrt(int(this->GranularityTrain[Y] / this->GranularityTrain[Y + 1])));
		for (int X = NM.Node[Y].ScaleRAmount - 1; X >= 0; X--) {
			if (NM.Node[Y].ScaleR[X] <= NM.Node[Y + 1].ScaleR[SearchScaleRIndex[Y + 1].End]) {
				SearchScaleRIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleRAmount - 1);
				break;
			}
		}
	}











	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());









	//【zhangyuantest】
	int MatchIndex_Rough = 0;
	int MatchIndex_Fine = 1;
	int MatchIndex_Final = 2;





	//【1】在粗糙颗粒度层匹配
	int GranularityRough = this->GranularityTrain[MatchIndex_Rough];
	//
	int  MatchIndex = MatchIndex_Rough;
	//
	////【1.1】计算粗糙颗粒度层resize后的图
	HBitmap* PyramidSRough = new HBitmap();
	HBitmap* PyramidSMaskRough = new HBitmap();
	//
	Status = TM_CreateGaussResizeImage(*Src, *PyramidSRough, GranularityRough);
	if (this->flagMask != 0) {
		Status = TM_CreateGaussResizeImage(*Mask, *PyramidSMaskRough, GranularityRough);
	}
	//【1.2】计算粗糙颗粒度层的旋转、缩放起始终止索引
	for (int X = 0; X < NM.Node[MatchIndex_Rough].AngleAmount; X++) {
		if (TM_AbsF(this->AngleStart_run - NM.Node[MatchIndex_Rough].Angle[X]) < 1e-10) {
			SearchAngleIndex[MatchIndex_Rough].Start = TM_Max(X, 0);
			break;
		}
		else if (this->AngleStart_run < NM.Node[MatchIndex_Rough].Angle[X]) {
			SearchAngleIndex[MatchIndex_Rough].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[MatchIndex_Rough].AngleAmount - 1; X >= 0; X--) {
		if (TM_AbsF(this->AngleStart_run + this->AngleExtent_run - NM.Node[MatchIndex_Rough].Angle[X]) < 1e-10) {
			SearchAngleIndex[MatchIndex_Rough].End = X;
			break;
		}
		else if (this->AngleStart_run + this->AngleExtent_run > NM.Node[MatchIndex_Rough].Angle[X]) {
			SearchAngleIndex[MatchIndex_Rough].End = X;
			break;
		}
	}
	//
	for (int X = 0; X < NM.Node[MatchIndex_Rough].ScaleRAmount; X++) {
		if (this->ScaleMin_run <= NM.Node[MatchIndex_Rough].ScaleR[X]) {
			if (TM_AbsF(this->ScaleMin_run - NM.Node[MatchIndex_Rough].ScaleR[X]) < 1e-10) {
				SearchScaleRIndex[MatchIndex_Rough].Start = TM_Max(X, 0);
				break;
			}
			else {
				SearchScaleRIndex[MatchIndex_Rough].Start = TM_Max(X - 1, 0);
				break;
			}
		}
	}
	for (int X = NM.Node[MatchIndex_Rough].ScaleRAmount - 1; X >= 0; X--) {
		if (this->ScaleMax_run >= NM.Node[MatchIndex_Rough].ScaleR[X]) {
			SearchScaleRIndex[MatchIndex_Rough].End = X;
			break;
		}
	}
	//【1.3】如果没有预训练模型，分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[MatchIndex_Rough].End - SearchAngleIndex[MatchIndex_Rough].Start + 1) * (SearchScaleRIndex[MatchIndex_Rough].End - SearchScaleRIndex[MatchIndex_Rough].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			NumMatchesResult = 0;
			//
			if (PyramidSRough != NULL)	std::free(PyramidSRough);
			if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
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
		for (int Y = SearchAngleIndex[MatchIndex_Rough].Start, Pos = 0; Y <= SearchAngleIndex[MatchIndex_Rough].End; Y++)
		{
			int Index = Y * NM.Node[MatchIndex_Rough].ScaleRAmount;
			for (int X = SearchScaleRIndex[MatchIndex_Rough].Start; X <= SearchScaleRIndex[MatchIndex_Rough].End; X++)
			{
				//	为了速度，当放大的时候考虑不排序，不删除重复的点，缩小的时候就要考虑排序删除不同的点
				if (NM.Node[MatchIndex_Rough].ScaleR[X] > 1.0f) {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex_Rough], NM.Node[MatchIndex_Rough].Angle[Y], NM.Node[MatchIndex_Rough].ScaleR[X], NM.Node[MatchIndex_Rough].ScaleR[X], true, false, NSRT[Pos]);
				}
				else {
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex_Rough], NM.Node[MatchIndex_Rough].Angle[Y], NM.Node[MatchIndex_Rough].ScaleR[X], NM.Node[MatchIndex_Rough].ScaleR[X], true, false, NSRT[Pos]);
				}
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (PyramidSRough != NULL)	std::free(PyramidSRough);
					if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);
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
				NM.Node[MatchIndex_Rough].NSRT[Index + X].Left = NSRT[Pos].Left;
				NM.Node[MatchIndex_Rough].NSRT[Index + X].Top = NSRT[Pos].Top;
				NM.Node[MatchIndex_Rough].NSRT[Index + X].Width = NSRT[Pos].Width;
				NM.Node[MatchIndex_Rough].NSRT[Index + X].Height = NSRT[Pos].Height;
				Pos++;
			}
		}
	}
	//【1.4】数据准备
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidSRough->Width, SrcH_T = PyramidSRough->Height;								//	计算最顶层的得分和获取相应的候选点																										//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	//
	for (int Y = SearchAngleIndex[MatchIndex_Rough].Start, Pos = 0; Y <= SearchAngleIndex[MatchIndex_Rough].End; Y++)
	{
		int Index = Y * NM.Node[MatchIndex_Rough].ScaleRAmount;
		for (int X = SearchScaleRIndex[MatchIndex_Rough].Start; X <= SearchScaleRIndex[MatchIndex_Rough].End; X++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0)
				RT = NM.Node[MatchIndex_Rough].NSRT[Index + X];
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
	//
	if ((LocalMax == NULL) || (TempScore == NULL) || (Cadidate == NULL) || (CadidateT == NULL) || (GradX_S == NULL) || (GradY_S == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (PyramidSRough != NULL)	std::free(PyramidSRough);
		if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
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
	//【1.5】计算Sobel梯度图
	int NewLowContrast = TM_Max((int)(NM.MinContrast * powf(0.95f, (float)GranularityRough)), 5);
	//int NewLowContrast = NM.MinContrast;   //*5.6568
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(*PyramidSRough, GradX_S, GradY_S, max(NewLowContrast,1));
	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(*PyramidSRough, *PyramidSMaskRough, GradX_S, GradY_S, max(NewLowContrast, 1));

	}
	////////////zhangyuantest
	cv::Mat GradX_Smat(PyramidSRough->Height, PyramidSRough->Width, CV_32FC1, GradX_S, PyramidSRough->Width *4);
	cv::Mat GradY_Smat(PyramidSRough->Height, PyramidSRough->Width, CV_32FC1, GradY_S, PyramidSRough->Width * 4);
	//【1.6】计算顶层金字塔所有满足要求的匹配点
	float NewMinScore = this->MinScore_run*0.95;
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int YY = SearchAngleIndex[MatchIndex_Rough].Start, Pos = 0; YY <= SearchAngleIndex[MatchIndex_Rough].End; YY++)
	{
		int Index = YY * NM.Node[MatchIndex_Rough].ScaleRAmount;
		for (int XX = SearchScaleRIndex[MatchIndex_Rough].Start; XX <= SearchScaleRIndex[MatchIndex_Rough].End; XX++)
		{
			Shape_RotatedTemplate RT;
			if (NM.Pregeneration != 0) {
				RT = NM.Node[MatchIndex_Rough].NSRT[Index + XX];
			}
			else {
				RT = NSRT[Pos++];
			}
			int ValidW_T = SrcW_T - RT.Width + 1;
			int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
			{
				//【1】原始版本：查表
				//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
				Status = TM_Shape_MatchTemplate_Greed(*PyramidSRough, RT, GradX_S, GradY_S, NM.Metric, NewMinScore, this->Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (PyramidSRough != NULL)	std::free(PyramidSRough);
					if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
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
				}\
				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (PyramidSRough != NULL)	std::free(PyramidSRough);
					if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)			std::free(TempScore);
					if (Cadidate != NULL)			std::free(Cadidate);
					if (CadidateT != NULL)			std::free(CadidateT);
					if (GradX_S != NULL)			std::free(GradX_S);
					if (GradY_S != NULL)			std::free(GradY_S);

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


				//【2】
			}
		}
	}
	//  整理匹配点，保留有效匹配点
	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;									//	注意赋值
		//
		if (PyramidSRough != NULL)	std::free(PyramidSRough);
		if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)			std::free(TempScore);
		if (Cadidate != NULL)			std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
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
	


	////zhangyuantest:显示当前最高分匹配结果看下对不对
	//cv::Mat PyramidSRoughmat(PyramidSRough->Height, PyramidSRough->Width, CV_8UC1, PyramidSRough->Data, PyramidSRough->Stride);
	//cv::cvtColor(PyramidSRoughmat, PyramidSRoughmat, cv::COLOR_GRAY2BGR);
	////
	//for (int i = 0; i < 1;i++) {
	//	int index = Cadidate[i].AngleIndex* NM.Node[MatchIndex_Rough].ScaleRAmount + Cadidate[i].ScaleRIndex;
	//	//
	//	double r = Cadidate[i].Row - NM.Node[0].NSRT[index].Top + (NM.Height / this->GranularityTrain[0] - 1) * 0.5f;
	//	double c = Cadidate[i].Col - NM.Node[0].NSRT[index].Left + (NM.Width / this->GranularityTrain[0] - 1) * 0.5f;
	//	r -= this->roi_comparetodilate.y/this->GranularityTrain[0];
	//	c -= this->roi_comparetodilate.x / this->GranularityTrain[0];
	//	r += this->GranularityTrain[0] / 2;
	//	c += this->GranularityTrain[0] / 2;
	//	DrawCross(PyramidSRoughmat, cv::Point2d(c,r), 100, 45, cv::Scalar(0, 0, 255));
	//}





	time1 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());







	//[2]在精细颗粒度层匹配
	int GranularityFine = this->GranularityTrain[MatchIndex_Fine];
	HBitmap* PyramidSFine = new HBitmap();
	HBitmap* PyramidSMaskFine = new HBitmap();
	//
	if (GranularityFine < GranularityRough) {
		MatchIndex = MatchIndex_Fine;
		//
		//vector<double> GranularityFinescores;
		//
		Status = TM_CreateGaussResizeImage(*Src, *PyramidSFine, GranularityFine);
		if (this->flagMask != 0) {
			Status = TM_CreateGaussResizeImage(*Mask, *PyramidSMaskFine, GranularityFine);
		}
		//
		//计算粗糙颗粒度层的旋转、缩放起始终止索引
		for (int X = 0; X < NM.Node[MatchIndex_Fine].AngleAmount; X++) {
			if (TM_AbsF(this->AngleStart_run - NM.Node[MatchIndex_Fine].Angle[X]) < 1e-10) {
				SearchAngleIndex[MatchIndex_Fine].Start = TM_Max(X, 0);
				break;
			}
			else if (this->AngleStart_run < NM.Node[MatchIndex_Fine].Angle[X]) {
				SearchAngleIndex[MatchIndex_Fine].Start = TM_Max(X - 1, 0);
				break;
			}
		}
		for (int X = NM.Node[MatchIndex_Fine].AngleAmount - 1; X >= 0; X--) {
			if (TM_AbsF(this->AngleStart_run + this->AngleExtent_run - NM.Node[MatchIndex_Fine].Angle[X]) < 1e-10) {
				SearchAngleIndex[MatchIndex_Fine].End = X;
				break;
			}
			else if (this->AngleStart_run + this->AngleExtent_run > NM.Node[MatchIndex_Fine].Angle[X]) {
				SearchAngleIndex[MatchIndex_Fine].End = X;
				break;
			}
		}
		//
		for (int X = 0; X < NM.Node[MatchIndex_Fine].ScaleRAmount; X++) {
			if (this->ScaleMin_run <= NM.Node[MatchIndex_Fine].ScaleR[X]) {
				if (TM_AbsF(this->ScaleMin_run - NM.Node[MatchIndex_Fine].ScaleR[X]) < 1e-10) {
					SearchScaleRIndex[MatchIndex_Fine].Start = TM_Max(X, 0);
					break;
				}
				else {
					SearchScaleRIndex[MatchIndex_Fine].Start = TM_Max(X - 1, 0);
					break;
				}
			}
		}
		for (int X = NM.Node[MatchIndex_Fine].ScaleRAmount - 1; X >= 0; X--) {
			if (this->ScaleMax_run >= NM.Node[MatchIndex_Fine].ScaleR[X]) {
				SearchScaleRIndex[MatchIndex_Fine].End = X;
				break;
			}
		}
		//预训练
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
			NSRT_List = (int *)malloc(NM.Node[MatchIndex_Fine].AngleAmount * NM.Node[MatchIndex_Fine].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (PyramidSRough != NULL)	std::free(PyramidSRough);
				if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
				if (PyramidSFine != NULL)	std::free(PyramidSFine);
				if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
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
			memset(NSRT_List, 255, NM.Node[MatchIndex_Fine].AngleAmount * NM.Node[MatchIndex_Fine].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			float scalefine = GranularityTrain[MatchIndex_Rough] / GranularityTrain[MatchIndex_Fine];
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex - 2, SearchAngleIndex[MatchIndex_Fine].Start);
				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex + 2, SearchAngleIndex[MatchIndex_Fine].End);
				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex - 2, SearchScaleRIndex[MatchIndex_Fine].Start);
				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex + 2, SearchScaleRIndex[MatchIndex_Fine].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[MatchIndex_Fine].ScaleRAmount;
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
				if (PyramidSRough != NULL)	std::free(PyramidSRough);
				if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
				if (PyramidSFine != NULL)	std::free(PyramidSFine);
				if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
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
			for (int J = 0; J < NM.Node[MatchIndex_Fine].AngleAmount; J++)
			{
				int Index = J * NM.Node[MatchIndex_Fine].ScaleRAmount;
				for (int I = 0; I < NM.Node[MatchIndex_Fine].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[MatchIndex_Fine].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex_Fine], NM.Node[MatchIndex_Fine].Angle[J], NM.Node[MatchIndex_Fine].ScaleR[I], NM.Node[MatchIndex_Fine].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex_Fine], NM.Node[MatchIndex_Fine].Angle[J], NM.Node[MatchIndex_Fine].ScaleR[I], NM.Node[MatchIndex_Fine].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (PyramidSRough != NULL)	std::free(PyramidSRough);
							if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
							if (PyramidSFine != NULL)	std::free(PyramidSFine);
							if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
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
							if (NSRT_List != NULL)std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[MatchIndex_Fine].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[MatchIndex_Fine].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[MatchIndex_Fine].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[MatchIndex_Fine].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}
		////计算该层对应的量化角度值，无需计算响应表了，因为是局部计算
		int NewLowContrast1 = TM_Max((int)(NM.MinContrast * powf(0.95f, (float)GranularityFine)), 5);
		//int NewLowContrast1 = NM.MinContrast;// *5.6568;

		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(*PyramidSFine, GradX_S, GradY_S, max(NewLowContrast1, 1));
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(*PyramidSFine, *PyramidSMaskFine, GradX_S, GradY_S, max(NewLowContrast1, 1));
		}
		//////////zhangyuantest
		//cv::Mat GradX_Smat1(PyramidSFine->Height, PyramidSFine->Width, CV_32FC1, GradX_S, PyramidSFine->Width * 4);
		//cv::Mat GradY_Smat1(PyramidSFine->Height, PyramidSFine->Width, CV_32FC1, GradY_S, PyramidSFine->Width * 4);
		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (PyramidSRough != NULL)	std::free(PyramidSRough);
			if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
			if (PyramidSFine != NULL)	std::free(PyramidSFine);
			if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
			//
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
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
		NewMinScore = this->MinScore_run;
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[MatchIndex_Rough].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[MatchIndex_Rough].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[MatchIndex_Fine].Start, SearchAngleIndex[MatchIndex_Fine].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[MatchIndex_Fine].Start, SearchScaleRIndex[MatchIndex_Fine].End);
			//
			Shape_RotatedTemplate QR1 = NM.Node[MatchIndex_Fine].NSRT[TM_Min(PosY * NM.Node[MatchIndex_Fine].ScaleRAmount + PosX, NM.Node[MatchIndex_Fine].AngleAmount * NM.Node[MatchIndex_Fine].ScaleRAmount)];
			//	计算当前层的采样点
			float scalefine = 1.0 * GranularityTrain[MatchIndex_Rough] / GranularityTrain[MatchIndex_Fine];
			int SubX = 1.2*ceil(scalefine), AddX =1.2*ceil(scalefine), SubY = 1.2*ceil(scalefine), AddY = 1.2* ceil(scalefine);
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * scalefine + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * scalefine + QR1.Left  + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * scalefine + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * scalefine + QR1.Top+ 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex - 2, SearchAngleIndex[MatchIndex_Fine].Start);
			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex + 2, SearchAngleIndex[MatchIndex_Fine].End);
			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex - 2, SearchScaleRIndex[MatchIndex_Fine].Start);
			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex + 2, SearchScaleRIndex[MatchIndex_Fine].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[MatchIndex_Fine].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[MatchIndex_Fine].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartYY = EndY >= 0 ? max(0, StartY) : -1;
					int EndYY = StartY + RT.Height <= PyramidSFine->Height ? min(PyramidSFine->Height - RT.Height, EndY) : -1;
					int StartXX = EndX >= 0 ? max(0, StartX) : -1;
					int EndXX = StartX + RT.Width <= PyramidSFine->Width ? min(PyramidSFine->Width - RT.Width, EndX) : -1;
					//
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						//zhangyuantest:重要函数  _SSE
						Status = TM_Shape_UpdateLocalMaxInfo_SSE(*PyramidSFine, RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (PyramidSRough != NULL)	std::free(PyramidSRough);
							if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
							if (PyramidSFine != NULL)	std::free(PyramidSFine);
							if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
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
		//
		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (PyramidSRough != NULL)	std::free(PyramidSRough);
			if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
			if (PyramidSFine != NULL)	std::free(PyramidSFine);
			if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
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
			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			//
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
	}
	else {
		Status = TM_CreateGaussResizeImage(*Src, *PyramidSFine, GranularityFine);
		if (this->flagMask != 0) {
			Status = TM_CreateGaussResizeImage(*Mask, *PyramidSMaskFine, GranularityFine);
		}
	}













	//[3]处理完成后再按照重叠程度进行一次非极大值抑制
	if (CadidateAmount > 1)
	{
		int ValidAmountT = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转和缩放模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[0].Rect.Right - NM.Contours[0].Rect.Left + 1;
		int ContoursH = NM.Contours[0].Rect.Bottom - NM.Contours[0].Rect.Top + 1;				//	未做任何旋转的模板尺寸



		for (int Y = 1; Y < CadidateAmount; Y++)
		{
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

				////zhangyuantest
				//float OverlapArea = 0;
				//vector<cv::Point> intersectingRegion;
				//cv::rotatedRectangleIntersection(cv::RotatedRect(cv::Point(Center1.X, Center1.Y), cv::Size(ContoursW * Scale1, ContoursH * Scale1), Angle1),
				//	cv::RotatedRect(cv::Point(Center2.X, Center2.Y), cv::Size(ContoursW * Scale2, ContoursH * Scale2), Angle2), intersectingRegion);
				//if (intersectingRegion.size()>0) {
				//	OverlapArea = cv::contourArea(intersectingRegion);
				//}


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




	////zhangyuantest:显示当前最高分匹配结果看下对不对
	//cv::Mat PyramidSFinemat(PyramidSFine->Height, PyramidSFine->Width, CV_8UC1, PyramidSFine->Data, PyramidSFine->Stride);
	//cv::cvtColor(PyramidSFinemat, PyramidSFinemat, cv::COLOR_GRAY2BGR);
	////
	//for (int i = 0; i < CadidateAmount; i++) {
	//	int index = Cadidate[i].AngleIndex* NM.Node[MatchIndex_Fine].ScaleRAmount + Cadidate[i].ScaleRIndex;
	//	DrawCross(PyramidSFinemat, cv::Point2d(Cadidate[i].Col + 0.5*NM.Node[1].NSRT[index].Width,
	//		Cadidate[i].Row + 0.5*NM.Node[1].NSRT[index].Height), 100, 45, cv::Scalar(0, 0, 255));
	//}



	time2 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	//for (int i = 0; i < CadidateAmount; i++) {
	//	GranularityFinescores.push_back(Cadidate[i].Score);
	//}





	//[4]最终一次匹配
	int GranularityFinal = this->GranularityTrain[MatchIndex_Final];
	HBitmap* PyramidSFinal = new HBitmap();
	HBitmap* PyramidSMaskFinal = new HBitmap();
	if (GranularityFinal < GranularityFine) {
		start__ = static_cast<double>(cv::getTickCount());

		MatchIndex = MatchIndex_Final;
		//
		Status = TM_CreateGaussResizeImage(*Src, *PyramidSFinal, GranularityFinal);
		if (this->flagMask != 0) {
			Status = TM_CreateGaussResizeImage(*Mask, *PyramidSMaskFinal, GranularityFinal);
		}
		//
		//计算粗糙颗粒度层的旋转、缩放起始终止索引
		for (int X = 0; X < NM.Node[MatchIndex_Final].AngleAmount; X++) {
			if (TM_AbsF(this->AngleStart_run - NM.Node[MatchIndex_Final].Angle[X]) < 1e-10) {
				SearchAngleIndex[MatchIndex_Final].Start = TM_Max(X, 0);
				break;
			}
			else if (this->AngleStart_run < NM.Node[MatchIndex_Final].Angle[X]) {
				SearchAngleIndex[MatchIndex_Final].Start = TM_Max(X - 1, 0);
				break;
			}
		}
		for (int X = NM.Node[MatchIndex_Final].AngleAmount - 1; X >= 0; X--) {
			if (TM_AbsF(this->AngleStart_run + this->AngleExtent_run - NM.Node[MatchIndex_Final].Angle[X]) < 1e-10) {
				SearchAngleIndex[MatchIndex_Final].End = X;
				break;
			}
			else if (this->AngleStart_run + this->AngleExtent_run > NM.Node[MatchIndex_Final].Angle[X]) {
				SearchAngleIndex[MatchIndex_Final].End = X;
				break;
			}
		}
		//
		for (int X = 0; X < NM.Node[MatchIndex_Final].ScaleRAmount; X++) {
			if (this->ScaleMin_run <= NM.Node[MatchIndex_Final].ScaleR[X]) {
				if (TM_AbsF(this->ScaleMin_run - NM.Node[MatchIndex_Final].ScaleR[X]) < 1e-10) {
					SearchScaleRIndex[MatchIndex_Final].Start = TM_Max(X, 0);
					break;
				}
				else {
					SearchScaleRIndex[MatchIndex_Final].Start = TM_Max(X - 1, 0);
					break;
				}
			}
		}
		for (int X = NM.Node[MatchIndex_Final].ScaleRAmount - 1; X >= 0; X--) {
			if (this->ScaleMax_run >= NM.Node[MatchIndex_Final].ScaleR[X]) {
				SearchScaleRIndex[MatchIndex_Final].End = X;
				break;
			}
		}
		//预训练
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
			NSRT_List = (int *)malloc(NM.Node[MatchIndex_Final].AngleAmount * NM.Node[MatchIndex_Final].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (PyramidSRough != NULL)	std::free(PyramidSRough);
				if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
				if (PyramidSFine != NULL)	std::free(PyramidSFine);
				if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
				if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
				if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)			std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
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
			memset(NSRT_List, 255, NM.Node[MatchIndex_Final].AngleAmount * NM.Node[MatchIndex_Final].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			//
			float scaleFinal = GranularityTrain[MatchIndex_Fine] / GranularityTrain[MatchIndex_Final];
			//
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex - 2, SearchAngleIndex[MatchIndex_Final].Start);
				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex + 2, SearchAngleIndex[MatchIndex_Final].End);
				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex - 2, SearchScaleRIndex[MatchIndex_Final].Start);
				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex + 2, SearchScaleRIndex[MatchIndex_Final].End);
				for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
				{
					int Index = J * NM.Node[MatchIndex_Final].ScaleRAmount;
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
				if (PyramidSRough != NULL)	std::free(PyramidSRough);
				if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
				if (PyramidSFine != NULL)	std::free(PyramidSFine);
				if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
				if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
				if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
				//
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)			std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)			std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)			std::free(GradY_S);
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
			for (int J = 0; J < NM.Node[MatchIndex_Final].AngleAmount; J++)
			{
				int Index = J * NM.Node[MatchIndex_Final].ScaleRAmount;
				for (int I = 0; I < NM.Node[MatchIndex_Final].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						if (NM.Node[MatchIndex_Final].ScaleR[I] > 1.0f) {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex_Final], NM.Node[MatchIndex_Final].Angle[J], NM.Node[MatchIndex_Final].ScaleR[I], NM.Node[MatchIndex_Final].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex_Final], NM.Node[MatchIndex_Final].Angle[J], NM.Node[MatchIndex_Final].ScaleR[I], NM.Node[MatchIndex_Final].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (PyramidSRough != NULL)	std::free(PyramidSRough);
							if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
							if (PyramidSFine != NULL)	std::free(PyramidSFine);
							if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
							if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
							if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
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
							if (NSRT_List != NULL)std::free(NSRT_List);
							//if (SrcB.Data != NULL) free(SrcB.Data);
							this->isrunning = 0;
							return Status;
						}				//	记录相关数据
						//
						NM.Node[MatchIndex_Final].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[MatchIndex_Final].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[MatchIndex_Final].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[MatchIndex_Final].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}




		time0__ = ((double)cv::getTickCount() - start__) / cv::getTickFrequency() * 1000;
		start__ = static_cast<double>(cv::getTickCount());




		////计算该层对应的量化角度值，无需计算响应表了，因为是局部计算
		int NewLowContrast2 = TM_Max((int)(NM.MinContrast * powf(0.95f, (float)GranularityFinal)), 5);
		//int NewLowContrast2 = NM.MinContrast;// *5.6568;
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(*PyramidSFinal, GradX_S, GradY_S, max(NewLowContrast2, 1));
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(*PyramidSFinal, *PyramidSMaskFinal, GradX_S, GradY_S, max(NewLowContrast2, 1));
		}
		//////////zhangyuantest
		//cv::Mat GradX_Smat2(PyramidSFinal->Height, PyramidSFinal->Width, CV_32FC1, GradX_S, PyramidSFinal->Width * 4);
		//cv::Mat GradY_Smat2(PyramidSFinal->Height, PyramidSFinal->Width, CV_32FC1, GradY_S, PyramidSFinal->Width * 4);
		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (PyramidSRough != NULL)	std::free(PyramidSRough);
			if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
			if (PyramidSFine != NULL)	std::free(PyramidSFine);
			if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
			if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
			if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
			///
			if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)			std::free(CadidateT);
			if (GradX_S != NULL)			std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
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







		time1__ = ((double)cv::getTickCount() - start__) / cv::getTickFrequency() * 1000;
		start__ = static_cast<double>(cv::getTickCount());



		//
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			int Index = Cadidate[K].AngleIndex * NM.Node[MatchIndex_Fine].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[MatchIndex_Fine].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[MatchIndex_Final].Start, SearchAngleIndex[MatchIndex_Final].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[MatchIndex_Final].Start, SearchScaleRIndex[MatchIndex_Final].End);
			//
			Shape_RotatedTemplate QR1 = NM.Node[MatchIndex_Final].NSRT[TM_Min(PosY * NM.Node[MatchIndex_Final].ScaleRAmount + PosX, NM.Node[MatchIndex_Final].AngleAmount * NM.Node[MatchIndex_Final].ScaleRAmount)];
			//	计算当前层的采样点
			float scaleFinal = 1.0 * GranularityTrain[MatchIndex_Fine] / GranularityTrain[MatchIndex_Final];
			int SubX = 1.2* ceil(scaleFinal), AddX = 1.2*ceil(scaleFinal), SubY = 1.2* ceil(scaleFinal), AddY = 1.2* ceil(scaleFinal);
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * scaleFinal + QR1.Left + 0.4999999f  - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * scaleFinal + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * scaleFinal + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * scaleFinal + QR1.Top + 0.4999999f  + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex - 2, SearchAngleIndex[MatchIndex_Final].Start);
			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex + 2, SearchAngleIndex[MatchIndex_Final].End);
			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex - 2, SearchScaleRIndex[MatchIndex_Final].Start);
			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex + 2, SearchScaleRIndex[MatchIndex_Final].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//	求所有角度范围和尺度范围内的最佳得分信息
			for (int J = StartAngleIndex; J <= EndAngleIndex; J++)
			{
				int Index = J * NM.Node[MatchIndex_Final].ScaleRAmount;
				for (int I = StartScaleRIndex; I <= EndScaleRIndex; I++)
				{
					Shape_RotatedTemplate RT;
					if (NM.Pregeneration != 0) {
						RT = NM.Node[MatchIndex_Final].NSRT[Index + I];
					}
					else {
						RT = NSRT[NSRT_List[Index + I]];
					}
					//
					int StartYY = EndY >= 0 ? max(0, StartY) : -1;
					int EndYY = StartY + RT.Height <= PyramidSFinal->Height ? min(PyramidSFinal->Height - RT.Height, EndY) : -1;
					int StartXX = EndX >= 0 ? max(0, StartX) : -1;
					int EndXX = StartX + RT.Width <= PyramidSFinal->Width ? min(PyramidSFinal->Width - RT.Width, EndX) : -1;
					//
					if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
					{
						//zhangyuantest:重要函数
						Status = TM_Shape_UpdateLocalMaxInfo_SSE(*PyramidSFinal, RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (PyramidSRough != NULL)	std::free(PyramidSRough);
							if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
							if (PyramidSFine != NULL)	std::free(PyramidSFine);
							if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
							if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
							if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
							if (LocalMax != NULL)	std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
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
			if (1)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				//MR.Score = GranularityFinescores[K];    //控制最终分值取哪一层的
				Cadidate[ValidAmount++] = MR;

			}
		}
		CadidateAmount = ValidAmount;


		time2__ = ((double)cv::getTickCount() - start__) / cv::getTickFrequency() * 1000;
		start__ = static_cast<double>(cv::getTickCount());





		////zhangyuantest:显示当前最高分匹配结果看下对不对
		//cv::Mat PyramidSFinalmat(PyramidSFinal->Height, PyramidSFinal->Width, CV_8UC1, PyramidSFinal->Data, PyramidSFinal->Stride);
		//cv::cvtColor(PyramidSFinalmat, PyramidSFinalmat, cv::COLOR_GRAY2BGR);
		////
		//for (int i = 0; i < CadidateAmount; i++) {
		//	int index = Cadidate[i].AngleIndex* NM.Node[MatchIndex_Final].ScaleRAmount + Cadidate[i].ScaleRIndex;
		//	DrawCross(PyramidSFinalmat, cv::Point2d(Cadidate[i].Col + 0.5*NM.Node[2].NSRT[index].Width,
		//		Cadidate[i].Row + 0.5*NM.Node[2].NSRT[index].Height), 100, 45, cv::Scalar(0, 0, 255));
		//}


	}
	else {
		Status = TM_CreateGaussResizeImage(*Src, *PyramidSFinal, GranularityFinal);
		if (this->flagMask != 0) {
			Status = TM_CreateGaussResizeImage(*Mask, *PyramidSMaskFinal, GranularityFinal);
		}
	}









	time3 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());






	//[4]整理匹配结果
	
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[MatchIndex].Angle[Cadidate[Y].AngleIndex];
		Scale[Y] = NM.Node[MatchIndex].ScaleR[Cadidate[Y].ScaleRIndex];
		//
		if (Scale[Y] < this->ScaleMin_run) {
			Scale[Y] = this->ScaleMin_run;
		}
		if (Scale[Y] > this->ScaleMax_run) {
			Scale[Y] = this->ScaleMax_run;
		}

	}





	//亚像素处理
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
			NSRT_List = (int *)malloc(NM.Node[MatchIndex].AngleAmount * NM.Node[MatchIndex].ScaleRAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				NumMatchesResult = 0;
				//
				if (PyramidSRough != NULL)	std::free(PyramidSRough);
				if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
				if (PyramidSFine != NULL)	std::free(PyramidSFine);
				if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
				if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
				if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);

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
			memset(NSRT_List, 255, NM.Node[MatchIndex].AngleAmount * NM.Node[MatchIndex].ScaleRAmount * sizeof(int));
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
					if ((AngleIndexnow < SearchAngleIndex[MatchIndex].Start) || (AngleIndexnow > SearchAngleIndex[MatchIndex].End)) {
						continue;
					}
					for (int Y = -1; Y <= 1; Y++) {
						int ScaleRIndexnow = ScaleRIndex + Y;
						if ((ScaleRIndexnow < SearchScaleRIndex[MatchIndex].Start) || (ScaleRIndexnow > SearchScaleRIndex[MatchIndex].End)) {
							continue;
						}
						else {
							NSRT_List[AngleIndexnow * NM.Node[MatchIndex].ScaleRAmount + ScaleRIndexnow] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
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
				if (PyramidSRough != NULL)	std::free(PyramidSRough);
				if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
				if (PyramidSFine != NULL)	std::free(PyramidSFine);
				if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
				if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
				if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
				//
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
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
			for (int J = 0; J < NM.Node[MatchIndex].AngleAmount; J++)
			{
				int Index = J * NM.Node[MatchIndex].ScaleRAmount;
				for (int I = 0; I < NM.Node[MatchIndex].ScaleRAmount; I++)
				{
					if (NSRT_List[Index + I] != -1)								//	说明这个角度需要计算旋转后的模版数据
					{
						//zhangyuantest
						Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[MatchIndex], NM.Node[MatchIndex].Angle[J], NM.Node[MatchIndex].ScaleR[I], NM.Node[MatchIndex].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (PyramidSRough != NULL)	std::free(PyramidSRough);
							if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
							if (PyramidSFine != NULL)	std::free(PyramidSFine);
							if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
							if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
							if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)			std::free(TempScore);
							if (Cadidate != NULL)			std::free(Cadidate);
							if (CadidateT != NULL)			std::free(CadidateT);
							if (GradX_S != NULL)			std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);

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
						NM.Node[MatchIndex].NSRT[Index + I].Left = NSRT[NSRT_List[Index + I]].Left;
						NM.Node[MatchIndex].NSRT[Index + I].Top = NSRT[NSRT_List[Index + I]].Top;
						NM.Node[MatchIndex].NSRT[Index + I].Width = NSRT[NSRT_List[Index + I]].Width;
						NM.Node[MatchIndex].NSRT[Index + I].Height = NSRT[NSRT_List[Index + I]].Height;
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
			if ((AngleIndex - 1 >= SearchAngleIndex[MatchIndex].Start) && (AngleIndex + 1 <= SearchAngleIndex[MatchIndex].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(*PyramidSFinal, NSRT[NSRT_List[(AngleIndex - 1) * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(*PyramidSFinal, NSRT[NSRT_List[(AngleIndex - 0) * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(*PyramidSFinal, NSRT[NSRT_List[(AngleIndex + 1) * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(*PyramidSFinal, NM.Node[MatchIndex].NSRT[(AngleIndex - 1) * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(*PyramidSFinal, NM.Node[MatchIndex].NSRT[(AngleIndex - 0) * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(*PyramidSFinal, NM.Node[MatchIndex].NSRT[(AngleIndex + 1) * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				///[zhangyuantest]
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[MatchIndex].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[MatchIndex].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[MatchIndex].Angle[AngleIndex - 1], NM.Node[MatchIndex].Angle[AngleIndex - 0], NM.Node[MatchIndex].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}
			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
			if ((ScaleRIndex - 1 >= SearchScaleRIndex[MatchIndex].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[MatchIndex].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(*PyramidSFinal, NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(*PyramidSFinal, NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(*PyramidSFinal, NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(*PyramidSFinal, NM.Node[MatchIndex].NSRT[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(*PyramidSFinal, NM.Node[MatchIndex].NSRT[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(*PyramidSFinal, NM.Node[MatchIndex].NSRT[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				///[zhangyuantest]
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10) {
							Scale[Y] = NM.Node[MatchIndex].ScaleR[ScaleRIndex - 1];
						}
						else {
							Scale[Y] = NM.Node[MatchIndex].ScaleR[ScaleRIndex + 1];
						}
					}
					else
					{
						TM_SubPixel1D(NM.Node[MatchIndex].ScaleR[ScaleRIndex - 1], NM.Node[MatchIndex].ScaleR[ScaleRIndex - 0], NM.Node[MatchIndex].ScaleR[ScaleRIndex + 1], Value0, Value1, Value2, Scale[Y]);
					}
				}
			}

			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex]];
				}
				else
				{
					RT = NM.Node[MatchIndex].NSRT[Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex];
				}
				float Value[9];
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol - 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[0]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[1]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol + 1, OldRow - 1, GradX_S, GradY_S, NM.Metric, Value[2]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol - 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[3]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value[4]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol + 1, OldRow, GradX_S, GradY_S, NM.Metric, Value[5]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol - 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[6]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[7]);
				TM_Shape_CalcPointScore(*PyramidSFinal, RT, OldCol + 1, OldRow + 1, GradX_S, GradY_S, NM.Metric, Value[8]);
				//
				//Value[0] *= 0.95;
				//Value[2] *= 0.95;
				//Value[6] *= 0.95;
				//Value[8] *= 0.95;

				//
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
				//TM_SubPixel2D((float)OldCol, (float)OldRow , Value, Column[Y], Row[Y]);

			}
		}
	}












	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸   //1.0*
		float Width = (SinValue * round(NM.Height / this->GranularityTrain[MatchIndex]) + CosValue * round(NM.Width / this->GranularityTrain[MatchIndex])) * Scale[Y];
		float Height = (SinValue * round(NM.Width / this->GranularityTrain[MatchIndex]) + CosValue * round(NM.Height / this->GranularityTrain[MatchIndex])) * Scale[Y];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[MatchIndex].ScaleRAmount + Cadidate[Y].ScaleRIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[Y] = Row[Y] - NM.Node[MatchIndex].NSRT[NSRT_Index].Top + (int)Height /2;
		Column[Y] = Column[Y] - NM.Node[MatchIndex].NSRT[NSRT_Index].Left + (int)Width /2;
		//
		Row[Y] -= this->roi__Pyramids[MatchIndex].y;
		Column[Y] -= this->roi__Pyramids[MatchIndex].x;
		//
		Row[Y] *= this->GranularityTrain[MatchIndex];
		Column[Y] *= this->GranularityTrain[MatchIndex];

	}









	for (int Y = 0; Y < NumMatchesResult; Y++) {
		Row[Y] += this->offsetMaskCut_y;
		Column[Y] += this->offsetMaskCut_x;


		////
		Row[Y] += this->GranularityOffset[MatchIndex].y;
		Column[Y] += this->GranularityOffset[MatchIndex].x;
	}









	time4 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());








	//FreeMemory:
	if (PyramidSRough != NULL)	std::free(PyramidSRough);
	if (PyramidSMaskRough != NULL)	std::free(PyramidSMaskRough);
	if (PyramidSFine != NULL)	std::free(PyramidSFine);
	if (PyramidSMaskFine != NULL)	std::free(PyramidSMaskFine);
	if (PyramidSFinal != NULL)	std::free(PyramidSFinal);
	if (PyramidSMaskFinal != NULL)	std::free(PyramidSMaskFinal);
	//
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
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



///// 计算图像归一化的梯度信息
//int PMAlignTool::TM_Edge_Sobel_Src(HBitmap Src, float *GradientX, float *GradientY, int MinContrast)
//{
//	int Width = Src.Width, Height = Src.Height, Stride = Src.Stride;
//	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
//	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;
//
//	unsigned char *First = RowCopy;
//	unsigned char *Second = RowCopy + (Width + 2);
//	unsigned char *Third = RowCopy + (Width + 2) * 2;
//
//	memcpy(Second, Src.Data, 1);
//	memcpy(Second + 1, Src.Data, Width);													//	拷贝数据到中间位置
//	memcpy(Second + (Width + 1), Src.Data + (Width - 1), 1);
//
//	memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
//
//	memcpy(Third, Src.Data + Stride, 1);													//	拷贝第二行数据
//	memcpy(Third + 1, Src.Data + Stride, Width);
//	memcpy(Third + (Width + 1), Src.Data + Stride + (Width - 1), 1);
//
//	int BlockSize = 8, Block = Width / BlockSize;
//
//	for (int Y = 0; Y < Height; Y++)
//	{
//		unsigned char *LinePS = Src.Data + Y * Stride;
//		float *LinePX = GradientX + Y * Width;
//		float *LinePY = GradientY + Y * Width;
//		if (Y != 0)
//		{
//			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
//		}
//		if (Y == Height - 1)
//		{
//			memcpy(Third, Second, (Width + 2));
//		}
//		else
//		{
//			memcpy(Third, Src.Data + (Y + 1) * Stride, 1);
//			memcpy(Third + 1, Src.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
//			memcpy(Third + (Width + 1), Src.Data + (Y + 1) * Stride + (Width - 1), 1);
//		}
//		//__m128 MinC = _mm_set1_ps((float)MinContrast);
//		__m128 InvMinC = _mm_set1_ps(1.0f / MinContrast);
//		for (int X = 0; X < Block * BlockSize; X += BlockSize)
//		{
//			__m128i FirstP0 = _mm_loadl_epi64((__m128i *)(First + X));
//			__m128i FirstP1 = _mm_loadl_epi64((__m128i *)(First + X + 1));
//			__m128i FirstP2 = _mm_loadl_epi64((__m128i *)(First + X + 2));
//			__m128i SecondP0 = _mm_loadl_epi64((__m128i *)(Second + X));
//			__m128i SecondP2 = _mm_loadl_epi64((__m128i *)(Second + X + 2));
//			__m128i ThirdP0 = _mm_loadl_epi64((__m128i *)(Third + X));
//			__m128i ThirdP1 = _mm_loadl_epi64((__m128i *)(Third + X + 1));
//			__m128i ThirdP2 = _mm_loadl_epi64((__m128i *)(Third + X + 2));
//
//			__m128i LowX1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, ThirdP0), _mm_set1_epi8(1));
//			__m128i LowX2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(SecondP0, SecondP2), _mm_set1_epi16(2 | (-2 << 8)));
//			__m128i LowX3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP2, ThirdP2), _mm_set1_epi8(-1));
//			__m128i LowY1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, FirstP2), _mm_set1_epi8(1));
//			__m128i LowY2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP1, ThirdP1), _mm_set1_epi16(2 | (-2 << 8)));
//			__m128i LowY3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, ThirdP2), _mm_set1_epi8(-1));
//
//			//	X0	X1	X2	X3	X4	X5	X6	X7
//			__m128i LowX = _mm_add_epi16(_mm_add_epi16(LowX1, LowX2), LowX3);
//			//	Y0	Y1	Y2	Y3	Y4	Y5	Y6	Y7
//			__m128i LowY = _mm_add_epi16(_mm_add_epi16(LowY1, LowY2), LowY3);
//			//	X0	Y0	X1	Y1	X2	Y2	X3	Y3
//			__m128i LowXY = _mm_unpacklo_epi16(LowX, LowY);
//			//	X4	Y4	X5	Y5	X6	Y6	X7	Y7
//			__m128i HighXY = _mm_unpackhi_epi16(LowX, LowY);
//			//	X0 * X0 + Y0 * Y0		X1 * X1 + Y1 * Y1		X2 * X2 + Y2 * Y2		X3 * X3 + Y3 * Y3	
//			__m128i MagLI = _mm_madd_epi16(LowXY, LowXY);
//			//	X4 * X4 + Y4 * Y4		X5 * X5 + Y5 * Y5		X6 * X6 + Y6 * Y6		X7 * X7 + Y7 * Y7	
//			__m128i MagHI = _mm_madd_epi16(HighXY, HighXY);
//
//			__m128 InvMagL = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagLI));	//	会不会溢出呢
//			__m128 InvMagH = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagHI));
//
//			//	如果小于最小对比度，则把对应的值赋值为0
//			__m128 FlagL = _mm_cmpge_ps(InvMagL, InvMinC);
//			__m128 FlagH = _mm_cmpge_ps(InvMagH, InvMinC);
//
//
//			//	小于某个值就直接设置为0值，这样就不对对结果的得分产生影响，否则原图中一些平坦的区域的得分也会很高的（比如GradX = 1, GradY = 2）这种
//			_mm_storeu_ps(LinePX + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowX)), InvMagL), _mm_setzero_ps(), FlagL));
//			_mm_storeu_ps(LinePX + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowX, 8))), InvMagH), _mm_setzero_ps(), FlagH));
//			_mm_storeu_ps(LinePY + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowY)), InvMagL), _mm_setzero_ps(), FlagL));
//			_mm_storeu_ps(LinePY + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowY, 8))), InvMagH), _mm_setzero_ps(), FlagH));
//		}
//
//		for (int X = Block * BlockSize; X < Width; X++)
//		{
//			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
//			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
//			float Mag = sqrtf(DeriX * DeriX + DeriY * DeriY + 0.0f);
//			if (Mag < MinContrast)
//			{
//				LinePX[X] = 0;
//				LinePY[X] = 0;
//			}
//			else  //	归一化的梯度 
//			{
//				LinePX[X] = DeriX / Mag;
//				LinePY[X] = DeriY / Mag;
//			}
//		}
//	}
//	std::free(RowCopy);
//	return TM_STATUS_OK;
//}
//






/// 计算图像归一化的梯度信息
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
		__m128 InvMinCC = _mm_set1_ps(1.0f / MinContrast / MinContrast);
		__m128 InvMinC = _mm_set1_ps(1.0f / MinContrast );
		//
		int X = 0;
		for (; X < Block * BlockSize; X += BlockSize)
		{
			__m128i FirstP0 = _mm_loadl_epi64((__m128i *)(First + X));
			__m128i FirstP1 = _mm_loadl_epi64((__m128i *)(First + X + 1));
			__m128i FirstP2 = _mm_loadl_epi64((__m128i *)(First + X + 2));
			__m128i SecondP0 = _mm_loadl_epi64((__m128i *)(Second + X));
			__m128i SecondP2 = _mm_loadl_epi64((__m128i *)(Second + X + 2));
			__m128i ThirdP0 = _mm_loadl_epi64((__m128i *)(Third + X));
			__m128i ThirdP1 = _mm_loadl_epi64((__m128i *)(Third + X + 1));
			__m128i ThirdP2 = _mm_loadl_epi64((__m128i *)(Third + X + 2));
			//
			__m128i LowX1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, ThirdP0), _mm_set1_epi8(1));
			__m128i LowX2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(SecondP0, SecondP2), _mm_set1_epi16(2 | (-2 << 8)));
			__m128i LowX3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP2, ThirdP2), _mm_set1_epi8(-1));
			__m128i LowY1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, FirstP2), _mm_set1_epi8(1));
			__m128i LowY2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP1, ThirdP1), _mm_set1_epi16(2 | (-2 << 8)));
			__m128i LowY3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, ThirdP2), _mm_set1_epi8(-1));
			//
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



			//【原始实现】
			//{
				__m128 InvMagL = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagLI));
				__m128 InvMagH = _mm_rsqrt_ps(_mm_cvtepi32_ps(MagHI));
				__m128 FlagL = _mm_cmpge_ps(InvMagL, InvMinC);
				__m128 FlagH = _mm_cmpge_ps(InvMagH, InvMinC);
				_mm_storeu_ps(LinePX + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowX)), InvMagL), _mm_setzero_ps(), FlagL));
				_mm_storeu_ps(LinePX + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowX, 8))), InvMagH), _mm_setzero_ps(), FlagH));
				_mm_storeu_ps(LinePY + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowY)), InvMagL), _mm_setzero_ps(), FlagL));
				_mm_storeu_ps(LinePY + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowY, 8))), InvMagH), _mm_setzero_ps(), FlagH));
			//}


			//【zhangyuantest实现】
			//{
				//__m128 InvMagL_zy = _mm_cvtepi32_ps(MagLI);
				//__m128 InvMagH_zy = _mm_cvtepi32_ps(MagHI);
				//__m128 FlagL_zy = _mm_cmpge_ps(InvMagL_zy, InvMinCC);
				//__m128 FlagH_zy = _mm_cmpge_ps(InvMagH_zy, InvMinCC);
				//if (_mm_testz_ps(FlagL_zy, FlagL_zy)) {
				//	_mm_storeu_ps(LinePX + X + 0, _mm_setzero_ps());
				//	_mm_storeu_ps(LinePY + X + 0, _mm_setzero_ps());
				//}
				//else {
				//	__m128 InvMagL1_zy =_mm_rsqrt_ps(InvMagL_zy);
				//	FlagL_zy = _mm_cmpge_ps(InvMagL1_zy, InvMinC);
				//	_mm_storeu_ps(LinePX + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowX)), InvMagL1_zy), _mm_setzero_ps(), FlagL_zy));
				//	_mm_storeu_ps(LinePY + X + 0, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(LowY)), InvMagL1_zy), _mm_setzero_ps(), FlagL_zy));
				//}
				////
				//if (_mm_testz_ps(FlagH_zy, FlagH_zy)) {
				//	_mm_storeu_ps(LinePX + X + 4, _mm_setzero_ps());
				//	_mm_storeu_ps(LinePY + X + 4, _mm_setzero_ps());
				//}
				//else {
				//	__m128 InvMagH1_zy = _mm_rsqrt_ps(InvMagH_zy);
				//	FlagH_zy = _mm_cmpge_ps(InvMagH1_zy, InvMinC);
				//	_mm_storeu_ps(LinePX + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowX, 8))), InvMagH1_zy), _mm_setzero_ps(), FlagH_zy));
				//	_mm_storeu_ps(LinePY + X + 4, _mm_blendv_ps(_mm_mul_ps(_mm_cvtepi32_ps(_mm_cvtepi16_epi32(_mm_srli_si128(LowY, 8))), InvMagH1_zy), _mm_setzero_ps(), FlagH_zy));
				//}
			//}



		}
		//
		for (; X < Width; X++){
			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			float Mag =DeriX * DeriX + DeriY * DeriY + 0.0f;
			if (Mag < MinContrast*MinContrast)
			{
				LinePX[X] = 0;
				LinePY[X] = 0;
			}
			else  //	归一化的梯度 
			{
				Mag = sqrtf(Mag);
				LinePX[X] = DeriX / Mag;
				LinePY[X] = DeriY / Mag;
			}
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;
}





//【除顶层之外其他金字塔层匹配】：已知一个上层金字塔的匹配结果，在下一层金字塔扩大一圈，匹配这25个点的得分
int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, MatchResult &MR)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{
		//【1】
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
		for (int Z = 0; Z < NSRT.PointAmount; Z++)
		{
			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		//【2】
		int PointAmount = (EndY - StartY + 1) * (EndX - StartX + 1);
		if (PointAmount == 25)		//	可以看成是5个4 + 5个1
		{
			float NGV0 = 0, NGV1 = 0, NGV2 = 0, NGV3 = 0, NGV = 0;
			//
			//
			int SrcPos = StartY * SrcW + StartX;
			TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 0.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			//
			//
			SrcPos = (StartY + 1) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 1.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			//
			//
			SrcPos = (StartY + 2) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 2.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			//
			//
			SrcPos = (StartY + 3) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 3.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			//
			//
			SrcPos = (StartY + 4) * SrcW + StartX;
			if (MR.Score > MinScore)
			{
				MinScore = MR.Score;
				TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
			}
			TM_GetFourPointScore_Fast_Greed(GradX_S, GradY_S, Offset, SrcPos, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, Threshold, NGV0, NGV1, NGV2, NGV3);
			if (NGV0 > MR.Score) { MR.Score = NGV0;	MR.Col = StartX + 0.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV1 > MR.Score) { MR.Score = NGV1;	MR.Col = StartX + 1.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV2 > MR.Score) { MR.Score = NGV2;	MR.Col = StartX + 2.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			if (NGV3 > MR.Score) { MR.Score = NGV3;	MR.Col = StartX + 3.0f;	MR.Row = StartY + 4.0f;	MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			//
			//
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, StartY * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 0.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 1) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 1.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 2) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 2.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 3) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 3.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
			TM_GetSinglePointScore_Fast(GradX_S, GradY_S, Offset, (StartY + 4) * SrcW + StartX + 4, GradientX_T, GradientY_T, Metric, NSRT.PointAmount, NGV);
			if (NGV > MR.Score) { MR.Score = NGV;	MR.Col = StartX + 4.0f;	MR.Row = StartY + 4.0f;		MR.AngleIndex = AngleIndex; MR.ScaleRIndex = ScaleRIndex; MR.ScaleCIndex = ScaleCIndex; }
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





//【每次获取四个点的匹配结果】使用贪心算法一次性计算四个点的匹配值，调用前计算好阈值，以便提高速度
void PMAlignTool::TM_GetFourPointScore_Fast_Greed(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float *Threshold, float &Score0, float &Score1, float &Score2, float &Score3)
{
	Score0 = 0, Score1 = 0, Score2 = 0, Score3 = 0;
	float Sum0 = 0, Sum1 = 0, Sum2 = 0, Sum3 = 0;
	int StartIndex = 0;
	int BlockSize = 4, Block = PointAmount / BlockSize;
	for (int Y = 0; Y < PointAmount / 4; Y++)		//	数据大于0，才需要做判断的
	{
		if (Threshold[Y] >= 0)
		{
			StartIndex = Y;
			break;
		}
	}
	//
	__m128 Sum128 = _mm_setzero_ps();
	bool Flag = false;
	for (int Z = 0, Index = 0; Z < Block * BlockSize; Z += BlockSize, Index++)
	{
		__m128 GradX_T_128 = _mm_loadu_ps(GradX_T + Z);
		__m128 GradY_T_128 = _mm_loadu_ps(GradY_T + Z);
		//	加载对应位置的梯度
		__m128 GradX_S0_128 = _mm_loadu_ps(GradX_S + Offset[Z + 0] + SrcPos);
		__m128 GradX_S1_128 = _mm_loadu_ps(GradX_S + Offset[Z + 1] + SrcPos);
		__m128 GradX_S2_128 = _mm_loadu_ps(GradX_S + Offset[Z + 2] + SrcPos);
		__m128 GradX_S3_128 = _mm_loadu_ps(GradX_S + Offset[Z + 3] + SrcPos);
		//
		__m128 GradY_S0_128 = _mm_loadu_ps(GradY_S + Offset[Z + 0] + SrcPos);
		__m128 GradY_S1_128 = _mm_loadu_ps(GradY_S + Offset[Z + 1] + SrcPos);
		__m128 GradY_S2_128 = _mm_loadu_ps(GradY_S + Offset[Z + 2] + SrcPos);
		__m128 GradY_S3_128 = _mm_loadu_ps(GradY_S + Offset[Z + 3] + SrcPos);
		//	模板的梯度要拆解
		__m128 Dot0 = _mm_add_ps(_mm_mul_ps(GradX_S0_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(0, 0, 0, 0))), _mm_mul_ps(GradY_S0_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(0, 0, 0, 0))));
		__m128 Dot1 = _mm_add_ps(_mm_mul_ps(GradX_S1_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(1, 1, 1, 1))), _mm_mul_ps(GradY_S1_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(1, 1, 1, 1))));
		__m128 Dot2 = _mm_add_ps(_mm_mul_ps(GradX_S2_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(2, 2, 2, 2))), _mm_mul_ps(GradY_S2_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(2, 2, 2, 2))));
		__m128 Dot3 = _mm_add_ps(_mm_mul_ps(GradX_S3_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(3, 3, 3, 3))), _mm_mul_ps(GradY_S3_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(3, 3, 3, 3))));
		//
		if (Metric == TM_Metric_Ignore_Local_Polarity) {
			Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(_mm_abs_ps(Dot0), _mm_abs_ps(Dot1)), _mm_add_ps(_mm_abs_ps(Dot2), _mm_abs_ps(Dot3))));
		}
		else {
			Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(Dot0, Dot1), _mm_add_ps(Dot2, Dot3)));
		}
		//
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
	//
	if (Flag == false)
	{
		for (int Z = Block * BlockSize; Z < PointAmount; Z++)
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
		//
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
		if ((Score0 > 1) || (Score0 < -1))	Score0 = 0;
		if ((Score1 > 1) || (Score1 < -1))	Score1 = 0;
		if ((Score2 > 1) || (Score2 < -1))	Score2 = 0;
		if ((Score3 > 1) || (Score3 < -1))	Score3 = 0;
	}
	else
	{
		if (Metric == TM_Metric_Use_Polarity) {
			Score0 = Score1 = Score2 = Score3 = -1;
		}
		else {
			Score0 = Score1 = Score2 = Score3 = 0;
		}
	}
}







///【每次获取1个点的匹配结果】不考虑中间过程的计算单点的归一化梯度的得分值
void PMAlignTool::TM_GetSinglePointScore_Fast(float *GradX_S, float *GradY_S, int *Offset, int SrcPos, float *GradX_T, float *GradY_T, int Metric, int PointAmount, float &Score)
{
	Score = 0;
	float Sum = 0;
	float InvSampleAmount = 1.0f / PointAmount;
	int BlockSize = 4, Block = PointAmount / BlockSize;
	//
	__m128 Sum128 = _mm_setzero_ps();
	int Z = 0;
	for (; Z < Block * BlockSize; Z += BlockSize){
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
	for (; Z < PointAmount; Z++){
		float Dot = GradX_S[Offset[Z] + SrcPos] * GradX_T[Z] + GradY_S[Offset[Z] + SrcPos] * GradY_T[Z];
		if (Metric == TM_Metric_Ignore_Local_Polarity) {
			Sum += TM_AbsF(Dot);
		}
		else {
			Sum += Dot;
		}
	}
	//
	Sum += _mm_hsum_ps(Sum128);
	if (Metric == TM_Metric_Ignore_Global_Polarity) {
		Score = TM_AbsF(Sum) * InvSampleAmount;
	}
	else {
		Score = Sum * InvSampleAmount;
	}
	//	是否有必要呢
	if ((Score > 1) || (Score < -1)) {
		Score = 0;
	}
}





//【不贪心】【除顶层之外其他金字塔层匹配】：已知一个上层金字塔的匹配结果，在下一层金字塔扩大一圈，匹配这25个点的得分
int PMAlignTool::TM_Shape_UpdateLocalMaxInfo(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, MatchResult &MR)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{
		//【1】
		int SrcW = Src.Width;
		int PointAmount = NSRT.PointAmount;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		float *GradientX_T = NSRT.GradientX, *GradientY_T = NSRT.GradientY;
		//【2】
		int *Offset = (int *)malloc(PointAmount * sizeof(int));
		if (Offset == NULL)
		{
			Status = TM_STATUS_NULLREFRENCE;
			//
			if (Offset != NULL)			std::free(Offset);
			return Status;
		}
		for (int Z = 0; Z < PointAmount; Z++){
			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		//【3】
		for (int Y = StartY; Y <= EndY; Y++){
			for (int X = StartX; X <= EndX; X++){
				int SrcPos = Y * SrcW + X;


				//zhangyuantest
				float Sum = 0;
				for (int Z = 0; Z < PointAmount; Z++) {
					float Dot = GradX_S[Offset[Z] + SrcPos] * GradientX_T[Z] + GradY_S[Offset[Z] + SrcPos] * GradientY_T[Z];
					if (Metric == TM_Metric_Ignore_Local_Polarity) {
						Sum += TM_AbsF(Dot);
					}
					else {
						Sum += Dot;
					}
				}
				//
				float NGV = Sum * 1.0f / PointAmount;
				if ((NGV > 1) || (NGV < -1)) {
					NGV = 0;
				}


				//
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
		//FreeMemory:
		if (Offset != NULL)			std::free(Offset);
		return Status;
	}
}


__m256 _mm256_abs_ps(__m256 x) {
	// 创建一个掩码，所有位为1，除了符号位（最高位）为0
	const __m256 sign_mask = _mm256_set1_ps(-0.0f); // -0.0f 的二进制表示中，符号位为1，其他位为0
	// 按位与操作，清除符号位，得到绝对值
	return _mm256_andnot_ps(sign_mask, x);
}

//【不贪心】【除顶层之外其他金字塔层匹配】：已知一个上层金字塔的匹配结果，在下一层金字塔扩大一圈，匹配附近范围内点的得分
int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_SSE(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric, MatchResult &MR)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{
		//【1】
		int SrcW = Src.Width;
		int PointAmount = NSRT.PointAmount;
		float *GradientX_T = NSRT.GradientX;
		float *GradientY_T = NSRT.GradientY;
		int resultsize = (EndY - StartY + 1) * (EndX - StartX + 1);
		//【2】
		int heightcut = EndY - StartY + 1;
		int widthcut = EndX - StartX + 1;

		if (widthcut < 4) {
			//【不做额外加速】
			int* SrcPoss_ = new int[resultsize];
			int index_ = 0;
			//
			for (int Y = StartY; Y <= EndY; Y++) {
				for (int X = StartX; X <= EndX; X++) {
					SrcPoss_[index_++] = Y * SrcW + X;
				}
			}
			//
			float* resultscores_ = new float[resultsize]();
			for (int Z = 0; Z < PointAmount; Z++) {
				int OffsetZ = NSRT.PosY[Z] * SrcW + NSRT.PosX[Z];
				float GradientX_T_Z = GradientX_T[Z];
				float GradientY_T_Z = GradientY_T[Z];
				//
				int index = 0;
				//
				for (int Y = StartY; Y <= EndY; Y++) {
					for (int X = StartX; X <= EndX; X++) {
						int SrcPos = SrcPoss_[index];
						//
						float Dot = GradX_S[OffsetZ + SrcPos] * GradientX_T_Z + GradY_S[OffsetZ + SrcPos] * GradientY_T_Z;
						if (Metric == TM_Metric_Ignore_Local_Polarity) {
							resultscores_[index] += abs(Dot);
						}
						else {
							resultscores_[index] += Dot;
						}
						//
						index++;
					}
				}
			}
			//
			int indexmax = 0;
			for (int i = 1; i < resultsize; ++i) {
				if (resultscores_[i] > resultscores_[indexmax]) {
					indexmax = i;
				}
			}
			double NGV = resultscores_[indexmax] * 1.0f / PointAmount;
			//
			if (NGV > MR.Score) {
				MR.Score = NGV;
				MR.Col = (float)(indexmax % widthcut + StartX);
				MR.Row = (float)(indexmax / widthcut + StartY);
				MR.AngleIndex = AngleIndex;
				MR.ScaleRIndex = ScaleRIndex;
				MR.ScaleCIndex = ScaleCIndex;

			}
			//FreeMemory:
			delete[] SrcPoss_;
			delete[] resultscores_;
		}
		else if (widthcut < 8) {
			//【指令集加速】
			float* resultscores_ = new float[resultsize]();
			//#pragma omp parallel for
			for (int Z = 0; Z < PointAmount; Z++) {
				int OffsetZ = NSRT.PosY[Z] * SrcW + NSRT.PosX[Z];
				float GradientX_T_Z = GradientX_T[Z];
				float GradientY_T_Z = GradientY_T[Z];
				//
				__m128 GradientX_T_Z_128 = _mm_set_ps(GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z);
				__m128 GradientY_T_Z_128 = _mm_set_ps(GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z);
				//
				int index = 0;
				//
				for (int Y = StartY; Y <= EndY; Y++)
				{
					//[1]SSE
					int X = StartX;
					for (; X+4 < EndX; X+=4)
					{
						int SrcPos = Y * SrcW + X;
						//
						__m128 GradX_S_128 = _mm_loadu_ps(GradX_S + OffsetZ + SrcPos);
						__m128 GradY_S_128 = _mm_loadu_ps(GradY_S + OffsetZ + SrcPos);
						__m128 resultscores_128 = _mm_loadu_ps(resultscores_ + index);
						//
						__m128 Dot_128 = _mm_add_ps(_mm_mul_ps(GradientX_T_Z_128, GradX_S_128), _mm_mul_ps(GradientY_T_Z_128, GradY_S_128));
						//
						if (Metric == TM_Metric_Ignore_Local_Polarity) {
							Dot_128 = _mm_add_ps(resultscores_128, _mm_abs_ps(Dot_128));
						}
						else {
							Dot_128 = _mm_add_ps(resultscores_128, Dot_128);
						}
						//
						_mm_store_ps(resultscores_ + index, Dot_128);
						//
						index += 4;
					}
					//[2]处理最后一个值
					for (; X <= EndX; X += 1)
					{
						int SrcPos = Y * SrcW + X;
						//
						float Dot = GradX_S[OffsetZ + SrcPos] * GradientX_T_Z + GradY_S[OffsetZ + SrcPos] * GradientY_T_Z;
						if (Metric == TM_Metric_Ignore_Local_Polarity) {
							resultscores_[index] += abs(Dot);
						}
						else {
							resultscores_[index] += Dot;
						}
						//
						index++;
					}
				}
			}
			//
			int indexmax = 0;
			for (int i = 1; i < resultsize; ++i) {
				if (resultscores_[i] > resultscores_[indexmax]) {
					indexmax = i;
				}
			}
			//
			double NGV = resultscores_[indexmax] * 1.0f / PointAmount;
			//
			if (NGV > MR.Score) {
				MR.Score = NGV;
				MR.Col = (float)(indexmax % widthcut + StartX);
				MR.Row = (float)(indexmax / widthcut + StartY);
				MR.AngleIndex = AngleIndex;
				MR.ScaleRIndex = ScaleRIndex;
				MR.ScaleCIndex = ScaleCIndex;

			}
			//FreeMemory:
			delete[] resultscores_;
		}
		else {
		//【指令集加速】
		float* resultscores_ = new float[resultsize]();
		//#pragma omp parallel for
		for (int Z = 0; Z < PointAmount; Z++) {
			int OffsetZ = NSRT.PosY[Z] * SrcW + NSRT.PosX[Z];
			float GradientX_T_Z = GradientX_T[Z];
			float GradientY_T_Z = GradientY_T[Z];
			//
			__m256 GradientX_T_Z_256 = _mm256_set_ps(GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z);
			__m256 GradientY_T_Z_256 = _mm256_set_ps(GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z);
			//
			int index = 0;
			//
			for (int Y = StartY; Y <= EndY; Y++)
			{
				//[1]SSE
				int X = StartX;
				for (; X + 8 < EndX; X += 8)
				{
					int SrcPos = Y * SrcW + X;
					//
					__m256 GradX_S_256 = _mm256_loadu_ps(GradX_S + OffsetZ + SrcPos);
					__m256 GradY_S_256 = _mm256_loadu_ps(GradY_S + OffsetZ + SrcPos);
					__m256 resultscores_256 = _mm256_loadu_ps(resultscores_ + index);
					//
					__m256 Dot_256 = _mm256_add_ps(_mm256_mul_ps(GradientX_T_Z_256, GradX_S_256), _mm256_mul_ps(GradientY_T_Z_256, GradY_S_256));
					//
					if (Metric == TM_Metric_Ignore_Local_Polarity) {
						Dot_256 = _mm256_add_ps(resultscores_256, _mm256_abs_ps(Dot_256));
					}
					else {
						Dot_256 = _mm256_add_ps(resultscores_256, Dot_256);
					}
					//
					_mm256_store_ps(resultscores_ + index, Dot_256);
					//
					index += 8;
				}
				//[2]处理最后一个值
				for (; X <= EndX; X += 1)
				{
					int SrcPos = Y * SrcW + X;
					//
					float Dot = GradX_S[OffsetZ + SrcPos] * GradientX_T_Z + GradY_S[OffsetZ + SrcPos] * GradientY_T_Z;
					if (Metric == TM_Metric_Ignore_Local_Polarity) {
						resultscores_[index] += abs(Dot);
					}
					else {
						resultscores_[index] += Dot;
					}
					//
					index++;
				}
			}
		}
		//
		int indexmax = 0;
		for (int i = 1; i < resultsize; ++i) {
			if (resultscores_[i] > resultscores_[indexmax]) {
				indexmax = i;
			}
		}
		//
		double NGV = resultscores_[indexmax] * 1.0f / PointAmount;
		//
		if (NGV > MR.Score) {
			MR.Score = NGV;
			MR.Col = (float)(indexmax % widthcut + StartX);
			MR.Row = (float)(indexmax / widthcut + StartY);
			MR.AngleIndex = AngleIndex;
			MR.ScaleRIndex = ScaleRIndex;
			MR.ScaleCIndex = ScaleCIndex;

		}
		//FreeMemory:
		delete[] resultscores_;
        }
		//
		return Status;
	}
}







//【不贪心】【除顶层之外其他金字塔层匹配】：已知一个上层金字塔的匹配结果，在下一层金字塔扩大一圈，匹配这25个点的得分
int PMAlignTool::TM_Shape_UpdateLocalMaxInfo_25(HBitmap Src, Shape_RotatedTemplate NSRT, int AngleIndex, int ScaleRIndex, int ScaleCIndex, int StartX, int StartY, int EndX, int EndY, float *GradX_S, float *GradY_S, int Metric,  MatchResult &MR)
{
	int Status = TM_STATUS_OK;
	if (NSRT.PointAmount == 0)
	{
		return TM_STATUS_OK;
	}
	else
	{
		//【1】
		int SrcW = Src.Width;
		int PointAmount = NSRT.PointAmount;
		float *GradientX_T = NSRT.GradientX;
		float *GradientY_T = NSRT.GradientY;
		int resultsize = (EndY - StartY + 1) * (EndX - StartX + 1);
		//【2】
		int heightcut = EndY - StartY + 1;
		int widthcut = EndX - StartX + 1;
		if (widthcut <4) {
			//【不做额外加速】
			int* SrcPoss_ = new int[resultsize];
			int index_ = 0;
			//
			for (int Y = StartY; Y <= EndY; Y++) {
				for (int X = StartX; X <= EndX; X++) {
					SrcPoss_[index_++] = Y * SrcW + X;
				}
			}
			//
			float* resultscores_ = new float[resultsize]();
			for (int Z = 0; Z < PointAmount; Z++) {
				int OffsetZ = NSRT.PosY[Z] * SrcW + NSRT.PosX[Z];
				float GradientX_T_Z = GradientX_T[Z];
				float GradientY_T_Z = GradientY_T[Z];
				//
				int index = 0;
				//
				for (int Y = StartY; Y <= EndY; Y++) {
					for (int X = StartX; X <= EndX; X++) {
						int SrcPos = SrcPoss_[index];
						//
						float Dot = GradX_S[OffsetZ + SrcPos] * GradientX_T_Z + GradY_S[OffsetZ + SrcPos] * GradientY_T_Z;
						if (Metric == TM_Metric_Ignore_Local_Polarity) {
							resultscores_[index] += abs(Dot);
						}
						else {
							resultscores_[index] += Dot;
						}
						//
						index++;
					}
				}
			}
			//
			int indexmax = 0;
			for (int i = 1; i < resultsize; ++i) {
				if (resultscores_[i] > resultscores_[indexmax]) {
					indexmax = i;
				}
			}
			double NGV = resultscores_[indexmax] * 1.0f / PointAmount;
			//
			if (NGV > MR.Score) {
				MR.Score = NGV;
				MR.Col = (float)(indexmax % widthcut + StartX);
				MR.Row = (float)(indexmax / widthcut + StartY);
				MR.AngleIndex = AngleIndex;
				MR.ScaleRIndex = ScaleRIndex;
				MR.ScaleCIndex = ScaleCIndex;

			}
			//FreeMemory:
			delete[] SrcPoss_;
			delete[] resultscores_;
		}
		else {
			//【指令集加速】
			float* resultscores_ = new float[resultsize]();
//#pragma omp parallel for
			for (int Z = 0; Z < PointAmount; Z++) {
				int OffsetZ = NSRT.PosY[Z] * SrcW + NSRT.PosX[Z];
				float GradientX_T_Z = GradientX_T[Z];
				float GradientY_T_Z = GradientY_T[Z];
				//
				__m128 GradientX_T_Z_128 = _mm_set_ps(GradientX_T_Z, GradientX_T_Z, GradientX_T_Z, GradientX_T_Z);
				__m128 GradientY_T_Z_128 = _mm_set_ps(GradientY_T_Z, GradientY_T_Z, GradientY_T_Z, GradientY_T_Z);
				//
				int index = 0;
				//
				for (int Y = StartY; Y <= EndY; Y++)
				{
					//[1]处理前四个值
					{
						int SrcPos = Y * SrcW + StartX;
						//
						__m128 GradX_S_128 = _mm_loadu_ps(GradX_S + OffsetZ + SrcPos);
						__m128 GradY_S_128 = _mm_loadu_ps(GradY_S + OffsetZ + SrcPos);
						__m128 resultscores_128 = _mm_loadu_ps(resultscores_ + index);
						//
						__m128 Dot_128 = _mm_add_ps(_mm_mul_ps(GradientX_T_Z_128, GradX_S_128), _mm_mul_ps(GradientY_T_Z_128, GradY_S_128));
						//
						if (Metric == TM_Metric_Ignore_Local_Polarity) {
							Dot_128 = _mm_add_ps(resultscores_128, _mm_abs_ps(Dot_128));
						}
						else {
							Dot_128 = _mm_add_ps(resultscores_128, Dot_128);
						}
						//
						_mm_store_ps(resultscores_ + index, Dot_128);
						//
						index += 4;
					}
					//[2]处理最后一个值
					if (widthcut == 5)
					{
						int SrcPos = Y * SrcW + StartX + 4;
						//
						float Dot = GradX_S[OffsetZ + SrcPos] * GradientX_T_Z + GradY_S[OffsetZ + SrcPos] * GradientY_T_Z;
						if (Metric == TM_Metric_Ignore_Local_Polarity) {
							resultscores_[index] += abs(Dot);
						}
						else {
							resultscores_[index] += Dot;
						}
						//
						index++;
					}
				}
			}
			//
			int indexmax = 0;
			for (int i = 1; i < resultsize; ++i) {
				if (resultscores_[i] > resultscores_[indexmax]) {
					indexmax = i;
				}
			}
			//
			double NGV = resultscores_[indexmax] * 1.0f / PointAmount;
			//
			if (NGV > MR.Score) {
				MR.Score = NGV;		
				MR.Col = (float)(indexmax % widthcut+ StartX);
				MR.Row = (float)(indexmax / widthcut+ StartY);
				MR.AngleIndex = AngleIndex;
				MR.ScaleRIndex = ScaleRIndex;
				MR.ScaleCIndex = ScaleCIndex;

			}
			//FreeMemory:
			delete[] resultscores_;
		}
		//
		return Status;
	}
}









//计算两个匹配框的重叠面积，用于筛选结果重叠度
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
		for (int Z = 0; Z < PointAmount; Z++)
		{
			int Index = Offset + PosY[Z] * SrcW + PosX[Z];
			float Dot = GradX_S[Index] * GradX_T[Z] + GradY_S[Index] * GradY_T[Z];
			if (Metric == TM_Metric_Ignore_Local_Polarity)
				Sum += TM_AbsF(Dot);
			else
				Sum += Dot;
		}
		if (Metric == TM_Metric_Ignore_Global_Polarity) {
			Score = TM_AbsF(Sum) * InvSampleAmount;
		}
		else {
			Score = Sum * InvSampleAmount;
		}
		if (Score > 1) {
			Score = 1;
		}
		if (Score < -1) {
			Score = -1;
		}
		//if ((Score > 1) || (Score < -1)) { 
		//	Score = 0; 
		//}
	}
	return TM_STATUS_OK;
}
