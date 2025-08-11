#include"pch.h"
#include"PMAlignTool.h"




void PMAlignTool::setparameters_train(PMAlignToolParameters_train params) {
	this->ModelID = 0;
	//trainparameters
	this->NumLevels_train = params.NumLevels_train;
	this->AngleStart_train = params.AngleStart_train;
	this->AngleExtent_train = params.AngleExtent_train;
	this->AngleStep_train = params.AngleStep_train;
	this->ScaleMin_train = params.ScaleMin_train;
	this->ScaleMax_train = params.ScaleMax_train;
	this->ScaleStep_train = params.ScaleStep_train;
	this->Optimization_train = params.Optimization_train;
	this->Metric_train = params.Metric_train;
	this->LowThreshold_train = params.LowThreshold_train;
	this->HighThreshold_train = params.HighThreshold_train;
	this->MinContrast_train = params.MinContrast_train;
	this->MinComponentSize_train = params.MinComponentSize_train;
	this->Pregeneration_train = params.Pregeneration_train;
	//
	this->ScaleCMin_train = params.ScaleCMin_train;
	this->ScaleCMax_train = params.ScaleCMax_train;
	this->ScaleCStep_train = params.ScaleCStep_train;

}






//////【稳定版本：金字塔版本，修改角度和尺度的金字塔间传递策略】


int PMAlignTool::Create_Scaled_Shape_Model(HBitmap *Template_, HBitmap *Mask_, int& NumLevelsOut)
{
	//////zhangyuantest
	__m128i outsidesrli = _mm_srli_epi16(zero, 8);



	if (this->isrunning == 1) {
		return TM_STATUS_IsRunning;
	}
	//防冲突标志位
	this->istraining = 1;



	////测试代码
	//cv::Mat tt(Template->Height, Template->Width,CV_8UC1, Template->Data, Template->Stride);
	//cv::Mat mm(Mask->Height, Mask->Width, CV_8UC1, Mask->Data, Mask->Stride);


	////zhangyuantest:在这里截取小图
	HBitmap* Template = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat template_cut, mask_cut;
	if (this->flagMask_Assist == 0) {
		Template = Template_;
		Mask = Mask_;
	}
	else {
		int heightcut = this->maskrect_Assist.height;
		int widthcut = this->maskrect_Assist.width;
		template_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		mask_cut = cv::Mat(heightcut, widthcut, CV_8UC1);

		//抠图
		for (int r = 0; r < heightcut; r++) {
			uchar* datatemplate = Template_->Data + int(r + this->maskrect_Assist.y)*Template_->Stride;
			uchar* datatemplatecut = template_cut.ptr<uchar>(r);
			//
			uchar* datamaskassist = this->ImageMaskCut_Assist.ptr<uchar>(r);
			//
			uchar* datamask = Mask_->Data + int(r + this->maskrect_Assist.y)*Mask_->Stride;
			uchar* datamaskcut = mask_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datatemplate + (int)this->offsetMaskCut_x_Assist + c));
				_mm_storeu_si128((__m128i *)(datatemplatecut + c), p1aL_input);
				//
				__m128i p1aL_inputmask = _mm_loadu_si128((__m128i *)(datamask + (int)this->offsetMaskCut_x_Assist + c));
				__m128i p1aL_inputmaskassist = _mm_loadu_si128((__m128i *)(datamaskassist + (int)+c));
				//
				__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_inputmaskassist);
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
				__m128i p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
				//
				__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_inputmask, p1aL_inputmaskassist), multiparam_lo_128_8);
				__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_inputmask, 8), _mm_srli_epi16(p1aL_inputmaskassist, 8)), multiparam_lo_hi_128_8);
				__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
				//
				_mm_storeu_si128((__m128i *)(datamaskcut + c), p1aL_result);
			}
			for (; c < widthcut; c++) {
				datatemplatecut[c] = datatemplate[c + (int)this->offsetMaskCut_x_Assist];
				//
				if (datamaskassist[c] != 0)    //
				{
					datamaskcut[c] = datamask[c + (int)this->offsetMaskCut_x_Assist];
				}
				else {
					datamaskcut[c] = 0;
				}
			}
		}
		//
		Template->Height = heightcut;
		Template->Width = widthcut;
		Template->Stride = template_cut.step;
		Template->Data = template_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = mask_cut.step;
		Mask->Data = mask_cut.data;
	}




	//【0】准备工作1
	int Status = TM_STATUS_OK;
	if (Template->Stride / Template->Width != 1) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->NumLevels_train < 0) || (this->NumLevels_train > 15)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Optimization_train < 0) || (this->Optimization_train > 4)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Metric_train < 0) || (this->Metric_train > 1)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Pregeneration_train < 0) || (this->Pregeneration_train > 1)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	//
	//
	bool HasMask = (Mask != NULL);
	//
	int AutoThreshold = 0;
	if ((this->LowThreshold_train == 0) || (this->HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
	{
		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
		AutoThreshold = 1.0*AutoThreshold;
	}
	if (this->HighThreshold_train == 0)			this->HighThreshold_train = AutoThreshold;
	if (this->LowThreshold_train == 0)			this->LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
	if (this->MinContrast_train == 0)			this->MinContrast_train = this->HighThreshold_train / 2;
	this->MinContrast_train = TM_Max(this->MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
	/////zhangyuantest：取消对特征阈值设置不正确的上下限
	this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 0, 255 * 5.6568);
	this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 0, 255 * 5.6568);


	this->MinContrast_train = TM_ClampI(this->MinContrast_train, 0, 255);
	if (this->LowThreshold_train > this->HighThreshold_train)		this->HighThreshold_train = this->LowThreshold_train;
	if (this->MinContrast_train > this->LowThreshold_train)			this->MinContrast_train = this->LowThreshold_train;			//	最小对比度不能比低阈值还小

	int AutoLevel = max(TM_GetAutoPyramidLevelS(*Template), this->NumLevels_train);            //逻辑：短边到8


	this->ModelID = 0;													//	也要先将其初始化为0值，否则一旦ID分配失败，后续的释放也可能有问题（ID不为0，TM_Clear_Model会执行错误的free指令）
	HBitmap *PyramidT = NULL;										//	必须在前面将其声明而且要初始化为NULL，否则，如果在分配PyramidT之前就执行了FreeMemory，会导致这个变量不存在
	HBitmap *PyramidB = NULL;										//	我们的特征点需要从稍作去噪的图中获取，与其每次都旋转未去噪的图，不如在根源上去噪。
	HBitmap *PyramidM = NULL;										//	蒙版的金字塔信息
	HBitmap TemplateB;												//	保存模板图像的去噪结果
	TemplateB.Data = NULL;
	//
	Shape_Model*SM = (Shape_Model *)calloc(1, sizeof(Shape_Model));		//	用calloc分配，清零
	if (SM == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		this->Clear_Shape_Model();
		//
		this->istraining = 0;
		return Status;
	}
	this->ModelID = (IntPtr)(SM);
	//
	SM->Flag = 20230202;
	SM->NumLevels = SM->Reserved = AutoLevel;
	SM->AutoLevels = AutoLevel;
	SM->Width = Template->Width;
	SM->Height = Template->Height;
	SM->LowThreshold = this->LowThreshold_train;
	SM->HighThreshold = this->HighThreshold_train;
	SM->MinContrast = this->MinContrast_train;
	SM->Metric = this->Metric_train;
	SM->MinComponentSize = this->MinComponentSize_train;
	SM->Pregeneration = this->Pregeneration_train;
	//
	SM->Node = (Shape_Node *)calloc(SM->NumLevels, sizeof(Shape_Node));
	SM->Contours = (Shape_Contours *)calloc(SM->NumLevels, sizeof(Shape_Contours));
	PyramidT = (HBitmap *)calloc(AutoLevel, sizeof(HBitmap));
	PyramidB = (HBitmap *)calloc(AutoLevel, sizeof(HBitmap));
	PyramidM = (HBitmap *)calloc(AutoLevel, sizeof(HBitmap));
	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
	if (SM->Node == NULL || SM->Contours == NULL || PyramidT == NULL || PyramidB == NULL || PyramidM == NULL || TemplateB.Data == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}
	//




	//【2】对模板进行去噪
	//Status = TM_GaussBlur(Template->Data, TemplateB.Data, Template->Width, Template->Height, Template->Stride, 1.0);   //1.0f
	memcpy(TemplateB.Data, Template->Data, Template->Height*Template->Stride);


	////zhangyuantest显示当前canny结果图
	//cv::Mat Gausszy(Template->Height, Template->Width, CV_8UC1, TemplateB.Data, Template->Stride);



	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}


	//【3】模板图的各层高斯金字塔数据
	Status = TM_CreateGaussPyramid(*Template, PyramidT, AutoLevel, false);
	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}


	//【4】	模糊后的模板图的各层高斯金字塔数据
	Status = TM_CreateGaussPyramid(TemplateB, PyramidB, AutoLevel, false);
	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}



	//【5】模糊后的模板图的各层高斯金字塔数据
	if (HasMask == true)
	{
		Status = TM_CreateGaussPyramid(*Mask, PyramidM, AutoLevel, false);
		//
		if (Status != TM_STATUS_OK) {
			//
			this->Clear_Shape_Model();
			//
			if (PyramidT != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
				std::free(PyramidT);
			}
			if (PyramidB != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
				std::free(PyramidB);
			}
			if (PyramidM != NULL)			//	这个无论如何都是要释放的
			{
				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
				std::free(PyramidM);
			}
			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
			//
			this->istraining = 0;
			return Status;
		}
		for (int Y = 0; Y < AutoLevel; Y++)
		{
			Status = TM_Threshold(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride, 127);		//	高斯金字塔是个平滑的过程，必然会产生非黑白的像素，因此这里大于127，就设置为白色了，看是否有必要了
			//
			if (Status != TM_STATUS_OK) {
				//
				this->Clear_Shape_Model();
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}


			Status = TM_Dilate_3x3(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride);	//	边缘还要稍微做点扩展
			//
			if (Status != TM_STATUS_OK) {
				this->Clear_Shape_Model();
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}
		}
	}
	else
	{
		memset(PyramidM, 0, AutoLevel * sizeof(HBitmap));
	}




	//【6】为基础模版增加一些和尺度相关的信息

	//2024.12.04:zhangyuantest
	this->AngleStep_auto = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
	//
	Status = TM_GetAutoScaleStep(PyramidT[0], PyramidB[0], PyramidM[0], this->ScaleStep_auto, this->ScaleCStep_auto);
	this->ScaleStep_auto = TM_Min(this->ScaleStep_auto, this->ScaleCStep_auto);
	if (Status != TM_STATUS_OK) {
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}
	//
	SM->ScaleRMin = 1.0;
	SM->ScaleRMax = 1.0;
	//
	this->AngleSteps_auto.clear();
	this->ScaleSteps_auto.clear();
	this->ScaleCSteps_auto.clear();
	this->Contrasts_auto.clear();
	//
	this->NumLevels_Lowest = -1;
	//
	for (int Y = 0; Y < AutoLevel; Y++)
	{
		////zhangyuantest:记录每层金字塔的步长
		this->AngleSteps_auto.push_back(TM_GetAutoAngleStep(PyramidT[Y]) * 180 / TM_PI);   //*0.5
		//
		float ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel;
		Status = TM_GetAutoScaleStep(PyramidT[Y], PyramidB[Y], PyramidM[Y], ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel);
		this->ScaleSteps_auto.push_back(TM_Min(ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel));  //*0.5
		this->ScaleCSteps_auto.push_back(TM_Min(ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel));
		//


		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度
		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)Y)), 5);
		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)Y)), 5);
		this->Contrasts_auto.push_back(NewLowContrast);
		//
		SM->Node[Y].Width = PyramidT[Y].Width;
		SM->Node[Y].Height = PyramidT[Y].Height;
		SM->Node[Y].Reserved = -1;

		//	使用共同的创建轮廓的函数,注意每一层的最小组件数量也要相应的减少
		Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast,
			this->Optimization_train,max(this->MinComponentSize_train, int(min(Template->Height, Template->Width)*0.05)) >> Y, SM->Contours[Y]);

		if (Y == 0 && SM->Contours[Y].PointAmount <= 500 && this->NumLevels_Lowest == -1) {
			this->NumLevels_Lowest = 0;
		}
		else if (Y > 0 && SM->Contours[Y].PointAmount < 500 && SM->Contours[Y - 1].PointAmount >= 500) {
			this->NumLevels_Lowest = Y - 1;
		}


		if ((Status == TM_STATUS_SM_NOTENOUGHFEATURES) || (SM->Contours[Y].PointAmount < 20))
		{
			if (Y != 0)
			{
				SM->Reserved = AutoLevel;		//	保存旧的值
				SM->NumLevels = AutoLevel = Y;	//	设置为上一层的的值
				Status = TM_STATUS_OK;			//	恢复当前的程序状态
				break;							//	可以退出了，没必要在继续往下计算
			}
			else
			{
				SM->Reserved = AutoLevel;		//	保存旧的值
				SM->NumLevels = AutoLevel = 0;	//	
				Status = TM_STATUS_SM_NOTENOUGHFEATURES;			//	设定返回的错误码
				//
				{
					this->Clear_Shape_Model();
					if (PyramidT != NULL)			//	这个无论如何都是要释放的
					{
						TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
						std::free(PyramidT);
					}
					if (PyramidB != NULL)			//	这个无论如何都是要释放的
					{
						TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
						std::free(PyramidB);
					}
					if (PyramidM != NULL)			//	这个无论如何都是要释放的
					{
						if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
						std::free(PyramidM);
					}
					if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
					//
					this->istraining = 0;
					return Status;
				}
			}
		}
		if (Status != TM_STATUS_OK) {
			//
			this->Clear_Shape_Model();
			//
			if (PyramidT != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
				std::free(PyramidT);
			}
			if (PyramidB != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
				std::free(PyramidB);
			}
			if (PyramidM != NULL)			//	这个无论如何都是要释放的
			{
				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
				std::free(PyramidM);
			}
			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
			//
			this->istraining = 0;
			return Status;
		}
		//



		////【原版本：计算原始图像上的特征点用于显示】
		//if (Y == 0) {
		//	Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, TM_Optimization_Point_Reduction_None, this->MinComponentSize_train >> Y, SM->ContoursSubPixel);
		//	for (int i = 0; i < SM->ContoursSubPixel.PointAmount; i++) {
		//		SM->ContoursSubPixel.PosX[i] += 0.5;
		//		SM->ContoursSubPixel.PosY[i] += 0.5;
		//	}
		//	FeatureLength = 1;
		//}
	}




	
	//zhangyuantest0604:根据设置的最底层金字塔，映射到原始图上，作为SM->ContoursSubPixel给显示和最终匹配
	{
	    //zhangyuantest:0604
		int levelhigh = NumLevels_Lowest;
		Status = IM_Create_Shape_Model_Contours(PyramidT[levelhigh], PyramidB[levelhigh], PyramidM[levelhigh], this->LowThreshold_train, this->HighThreshold_train, TM_Optimization_Point_Reduction_None, this->MinComponentSize_train, SM->ContoursSubPixel);
		for (int i = 0; i < SM->ContoursSubPixel.PointAmount; i++) {
			for (int j = 0; j < levelhigh; j++) {
				SM->ContoursSubPixel.PosX[i] = (SM->ContoursSubPixel.PosX[i] * 2) + 0.5;  // 映射回上一层
				SM->ContoursSubPixel.PosY[i] = (SM->ContoursSubPixel.PosY[i] * 2) + 0.5;
			}
			//
			SM->ContoursSubPixel.PosX[i] += 0.5;
			SM->ContoursSubPixel.PosY[i] += 0.5;
		}
		SM->ContoursSubPixel.Width = SM->Contours[0].Width;
		SM->ContoursSubPixel.Height = SM->Contours[0].Height;
		SM->ContoursSubPixel.Rect = SM->Contours[0].Rect;
		//
		FeatureLength = pow(2, levelhigh);
	}



	//zytest
	//根据各个金字塔层数的特征点个数，判断选择哪个金字塔层作为最高金字塔层数（并把多余的金字塔层信息释放掉）
	NumLevelsOut = AutoLevel;
	for (int Y = 0; Y < AutoLevel; Y++) {
		if (Y == 0) {
			//for (int i = 0; i < SM->Contours[Y].PointAmount;i++) {
			//	SM->Contours[Y].PosX[i] += 0.5;
			//	SM->Contours[Y].PosY[i] += 0.5;
			//}
		}
		if (SM->Contours[Y].PointAmount < 20) {
			NumLevelsOut = max(Y - 1, 1);
			break;
		}
	}

	SM->Reserved = NumLevelsOut;
	this->NumLevels_train = NumLevelsOut;
	//释放多余层数据
	if (NumLevelsOut < AutoLevel) {
		Shape_Model *NM = (Shape_Model *)this->ModelID;
		//	节点数据
		//	轮廓数据
		if (NM->Contours != NULL)
		{
			for (int Y = NumLevelsOut; Y < AutoLevel; Y++)
			{
				if (NM->Contours[Y].PosX != NULL)	std::free(NM->Contours[Y].PosX);
				if (NM->Contours[Y].PosY != NULL)	std::free(NM->Contours[Y].PosY);
				if (NM->Contours[Y].Angle != NULL)	std::free(NM->Contours[Y].Angle);
			}
		}
	}






	//FreeMemory:
	if (Status != TM_STATUS_OK) {
		this->Clear_Shape_Model();
	}
	if (PyramidT != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
		std::free(PyramidT);
	}
	if (PyramidB != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
		std::free(PyramidB);
	}
	if (PyramidM != NULL)			//	这个无论如何都是要释放的
	{
		if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
		std::free(PyramidM);
	}
	if (TemplateB.Data != NULL)	std::free(TemplateB.Data);




	//
	this->istraining = 0;
	return Status;
}







bool PMAlignTool::Thiningzhangyuan(cv::Mat& srcImg)
{
	int height = srcImg.rows;
	int width = srcImg.cols;
	//
	for (int r = 0; r < height - 1; r++) {
		for (int c = 0; c < width - 1; c++) {
			//判断当前为左上角点的2*2块内有几个非0点
			int g1 = srcImg.at<uchar>(r, c) > 0;
			int g2 = srcImg.at<uchar>(r, c + 1) > 0;
			int g3 = srcImg.at<uchar>(r + 1, c + 1) > 0;
			int g4 = srcImg.at<uchar>(r + 1, c) > 0;
			if (g1 && g2 && g3) {
				srcImg.at<uchar>(r, c + 1) = 0;
			}
			else if (g2 && g3 && g4) {
				srcImg.at<uchar>(r + 1, c + 1) = 0;
			}
			else if (g3 && g4 && g1) {
				srcImg.at<uchar>(r + 1, c) = 0;
			}
			else if (g4 && g1 && g2) {
				srcImg.at<uchar>(r, c) = 0;
			}
		}
	}
	return true;
}




int PMAlignTool::IM_Create_Shape_Model_Contours_none(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours)
{
	int Status = TM_STATUS_OK;
	HBitmap Canny;
	int Width = Template.Width, Height = Template.Height, Stride = Template.Stride, Amount = 0;
	bool HasMask = (Mask.Data != NULL);
	float *PointX = NULL, *PointY = NULL, *Angle = NULL;
	Canny.Width = Width, Canny.Height = Height, Canny.Stride = Stride;
	Canny.Data = (unsigned char *)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if ((Canny.Data == NULL) || (RowCopy == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	//Status = TM_Canny(TemplateB.Data, Canny.Data, Width, Height, Stride, LowThreshold, HighThreshold);
	//////zhangyuandebugtest


	cv::Mat srcmat(Height, Width, CV_8UC1, TemplateB.Data, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny.Data, Stride);
	cv::Canny(srcmat, cannymat, LowThreshold, HighThreshold, 3, true);
	Thiningzhangyuan(cannymat);

	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	//	清除掉小于最小组件尺寸的组件（MinComponentSize为0或1时该函数不会有什么动作的）
	Status = TM_ClearComponentLessThanSpecificSize(Canny.Data, Canny.Data, Width, Height, Stride, MinComponentSize);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}



	//	获取亚像素精度的坐标
	Status = TM_GetSubPixelPos(Template.Data, Canny.Data, Width, Height, Stride, PointX, PointY, Angle, Amount);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	memset(&Contours, 0, sizeof(Contours));
	Contours.PointAmount = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					Contours.PointAmount++;
				}
			}
		}
	}
	//	如果这个时候没有提取到任何的特征信息，那么就说明我们的参数配置不合理，返回错误
	if (Contours.PointAmount == 0)
	{
		Status = TM_STATUS_SM_NOTENOUGHFEATURES;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	//	分配合适的内存
	Contours.Width = Width, Contours.Height = Height;
	Contours.PosX = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.PosY = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.Angle = (float *)malloc(Contours.PointAmount * sizeof(float));
	if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	获取特征点的位置和在原图中的梯度角度信息
	{
		unsigned char *First = RowCopy;
		unsigned char *Second = RowCopy + (Width + 2);
		unsigned char *Third = RowCopy + (Width + 2) * 2;

		memcpy(Second, Template.Data, 1);
		memcpy(Second + 1, Template.Data, Width);												//	拷贝数据到中间位置
		memcpy(Second + (Width + 1), Template.Data + (Width - 1), 1);
		memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
		memcpy(Third, Template.Data + Stride, 1);												//	拷贝第二行数据
		memcpy(Third + 1, Template.Data + Stride, Width);
		memcpy(Third + (Width + 1), Template.Data + Stride + (Width - 1), 1);

		for (int Y = 0, Index = 0, Pos = 0; Y < Height; Y++)
		{
			unsigned char *LinePC = Canny.Data + Y * Stride;
			unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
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
				memcpy(Third, Template.Data + (Y + 1) * Stride, 1);
				memcpy(Third + 1, Template.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + (Width + 1), Template.Data + (Y + 1) * Stride + (Width - 1), 1);
			}

			for (int X = 0; X < Width; X++)
			{
				if (LinePC[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
				{
					//	如果没有蒙版或者蒙版值大于127
					if ((HasMask == false) || (LinePM[X] > 127))
					{
						//	使用了简单的Sobel算法进行边缘梯度的检测
						int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
						int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
						Contours.PosX[Index] = PointX[Pos];			//	X
						Contours.PosY[Index] = PointY[Pos];			//	Y
																	//	使用的Opencv的快速版本fastatan2函数，返回的角度范围是[0,360]度,无论是基于夹角余弦的还是基于归一化梯度的，都可以借用这个角度
						Contours.Angle[Index] = TM_Atan2((float)DeriY, (float)DeriX);// Angle[Pos];			// TM_Atan2(DeriY, DeriX);	
						Index++;
					}
					Pos++;
				}
			}
		}
	}

	//	防止溢出，以及减少数据计算量
	int MaxAmount = Contours.PointAmount, PointAmount = Contours.PointAmount;

	if (Optimization == TM_Optimization_Point_Reduction_None)			//	全部保留
	{

	}
	else if (Optimization == TM_Optimization_Point_Reduction_High)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 4, 128), MaxAmount));			//	取1/16取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Medium)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), MaxAmount));			//	取1/8取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Low)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 2, 128), MaxAmount));			//	取1/4取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Auto)
	{
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), 1024));
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个

	}

	//	提取后的结果和原始分配的资源不匹配，则可以重新分配资源以减少对内存的占用
	if (Contours.PointAmount != PointAmount)
	{
		Contours.PointAmount = PointAmount;
		Contours.PosX = (float *)realloc(Contours.PosX, Contours.PointAmount * sizeof(float));
		Contours.PosY = (float *)realloc(Contours.PosY, Contours.PointAmount * sizeof(float));
		Contours.Angle = (float *)realloc(Contours.Angle, Contours.PointAmount * sizeof(float));
		if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (Canny.Data != NULL)			free(Canny.Data);
			if (RowCopy != NULL)			free(RowCopy);
			if (PointX != NULL)				free(PointX);
			if (PointY != NULL)				free(PointY);
			if (Angle != NULL)				free(Angle);
			if (Status != TM_STATUS_OK)
			{
				if (Contours.PosX != NULL)		free(Contours.PosX);
				if (Contours.PosY != NULL)		free(Contours.PosY);
				if (Contours.Angle != NULL)		free(Contours.Angle);
			}
			return Status;
		}
	}
	//	保留未旋转时的特征点的边界范围，以便后续做Overlap时方便。
	int Left = Width, Right = -1, Top = Height, Bottom = -1;
	for (int Y = 0; Y < Contours.PointAmount; Y++)
	{
		//	获取有效点的坐标范围
		if (Left > (int)Contours.PosX[Y])			Left = (int)Contours.PosX[Y];
		if (Top > (int)Contours.PosY[Y])			Top = (int)Contours.PosY[Y];
		if (Right < (int)Contours.PosX[Y])			Right = (int)Contours.PosX[Y];
		if (Bottom < (int)Contours.PosY[Y])			Bottom = (int)Contours.PosY[Y];
	}
	//	设置范围
	Contours.Rect.Left = Left;
	Contours.Rect.Top = Top;
	Contours.Rect.Right = Right;
	Contours.Rect.Bottom = Bottom;
	//FreeMemory:
	if (Canny.Data != NULL)			free(Canny.Data);
	if (RowCopy != NULL)			free(RowCopy);
	if (PointX != NULL)				free(PointX);
	if (PointY != NULL)				free(PointY);
	if (Angle != NULL)				free(Angle);
	if (Status != TM_STATUS_OK)
	{
		if (Contours.PosX != NULL)		free(Contours.PosX);
		if (Contours.PosY != NULL)		free(Contours.PosY);
		if (Contours.Angle != NULL)		free(Contours.Angle);
	}
	return Status;
}



/// 创建模型轮廓信息，和Halcon接口一致，同时也为后续的其他角度的边缘信息获取提供了基础
int PMAlignTool::IM_Create_Shape_Model_Contours_reference(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours)
{
	int Status = TM_STATUS_OK;
	HBitmap Canny;
	int Width = Template.Width, Height = Template.Height, Stride = Template.Stride, Amount = 0;
	bool HasMask = (Mask.Data != NULL);
	float *PointX = NULL, *PointY = NULL, *Angle = NULL;
	Canny.Width = Width, Canny.Height = Height, Canny.Stride = Stride;
	Canny.Data = (unsigned char *)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if ((Canny.Data == NULL) || (RowCopy == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	//Status = TM_Canny(TemplateB.Data, Canny.Data, Width, Height, Stride, LowThreshold, HighThreshold);
	//////zhangyuandebugtest
	//
	//if (Status != TM_STATUS_OK) {
	//	//
	//	if (Canny.Data != NULL)			free(Canny.Data);
	//	if (RowCopy != NULL)			free(RowCopy);
	//	if (PointX != NULL)				free(PointX);
	//	if (PointY != NULL)				free(PointY);
	//	if (Angle != NULL)				free(Angle);
	//	if (Status != TM_STATUS_OK)
	//	{
	//		if (Contours.PosX != NULL)		free(Contours.PosX);
	//		if (Contours.PosY != NULL)		free(Contours.PosY);
	//		if (Contours.Angle != NULL)		free(Contours.Angle);
	//	}
	//	return Status;
	//}


	cv::Mat srcmat(Height, Width, CV_8UC1, TemplateB.Data, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny.Data, Stride);
	cv::Canny(srcmat, cannymat, LowThreshold*200, HighThreshold *200, 7, true);
	//cv::Canny(srcmat, cannymat, LowThreshold, HighThreshold, 3, true);



	//	清除掉小于最小组件尺寸的组件（MinComponentSize为0或1时该函数不会有什么动作的）
	Status = TM_ClearComponentLessThanSpecificSize(Canny.Data, Canny.Data, Width, Height, Stride, MinComponentSize);



	Thiningzhangyuan(cannymat);

	


	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}


	//std::vector<Region> connectionsimagethresh;
	//this->GetConnections_FromBinaryImage(cannymat, connectionsimagethresh, 0, 0, -1);
	//for (int I = 0; I < connectionsimagethresh.size(); I++) {
	//	if (connectionsimagethresh[I].area< MinComponentSize) {
	//		this->DrawConnection(cannymat, connectionsimagethresh[I], 0);
	//	}
	//}







	//////zhangyuantest显示当前canny结果图
	//cv::Mat cannyzy(Height, Width,CV_8UC1, Canny.Data, Stride);



	//	获取亚像素精度的坐标
	Status = TM_GetSubPixelPos(Template.Data, Canny.Data, Width, Height, Stride, PointX, PointY, Angle, Amount);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	memset(&Contours, 0, sizeof(Contours));
	Contours.PointAmount = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					Contours.PointAmount++;
				}
			}
		}
	}
	//	如果这个时候没有提取到任何的特征信息，那么就说明我们的参数配置不合理，返回错误
	if (Contours.PointAmount == 0)
	{
		Status = TM_STATUS_SM_NOTENOUGHFEATURES;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	//	分配合适的内存
	Contours.Width = Width, Contours.Height = Height;
	Contours.PosX = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.PosY = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.Angle = (float *)malloc(Contours.PointAmount * sizeof(float));
	if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	获取特征点的位置和在原图中的梯度角度信息
	{
		unsigned char *First = RowCopy;
		unsigned char *Second = RowCopy + (Width + 2);
		unsigned char *Third = RowCopy + (Width + 2) * 2;

		memcpy(Second, Template.Data, 1);
		memcpy(Second + 1, Template.Data, Width);												//	拷贝数据到中间位置
		memcpy(Second + (Width + 1), Template.Data + (Width - 1), 1);
		memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
		memcpy(Third, Template.Data + Stride, 1);												//	拷贝第二行数据
		memcpy(Third + 1, Template.Data + Stride, Width);
		memcpy(Third + (Width + 1), Template.Data + Stride + (Width - 1), 1);

		for (int Y = 0, Index = 0, Pos = 0; Y < Height; Y++)
		{
			unsigned char *LinePC = Canny.Data + Y * Stride;
			unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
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
				memcpy(Third, Template.Data + (Y + 1) * Stride, 1);
				memcpy(Third + 1, Template.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + (Width + 1), Template.Data + (Y + 1) * Stride + (Width - 1), 1);
			}

			for (int X = 0; X < Width; X++)
			{
				if (LinePC[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
				{
					//	如果没有蒙版或者蒙版值大于127
					if ((HasMask == false) || (LinePM[X] > 127))
					{
						//	使用了简单的Sobel算法进行边缘梯度的检测
						int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
						int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
						Contours.PosX[Index] = PointX[Pos];			//	X
						Contours.PosY[Index] = PointY[Pos];			//	Y
																	//	使用的Opencv的快速版本fastatan2函数，返回的角度范围是[0,360]度,无论是基于夹角余弦的还是基于归一化梯度的，都可以借用这个角度
						Contours.Angle[Index] = TM_Atan2((float)DeriY, (float)DeriX);// Angle[Pos];			// TM_Atan2(DeriY, DeriX);	
						Index++;
					}
					Pos++;
				}
			}
		}
	}

	//	防止溢出，以及减少数据计算量
	int MaxAmount = Contours.PointAmount, PointAmount = Contours.PointAmount;

	if (Optimization == TM_Optimization_Point_Reduction_None)			//	全部保留
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个
	}
	else if (Optimization == TM_Optimization_Point_Reduction_High)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 4, 128), MaxAmount));			//	取1/16取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Medium)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), MaxAmount));			//	取1/8取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Low)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 2, 128), MaxAmount));			//	取1/4取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Auto)
	{
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), 1028));			//	取1/8取样点
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), 1028));
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个

	}

	//	提取后的结果和原始分配的资源不匹配，则可以重新分配资源以减少对内存的占用
	if (Contours.PointAmount != PointAmount)
	{
		Contours.PointAmount = PointAmount;
		Contours.PosX = (float *)realloc(Contours.PosX, Contours.PointAmount * sizeof(float));
		Contours.PosY = (float *)realloc(Contours.PosY, Contours.PointAmount * sizeof(float));
		Contours.Angle = (float *)realloc(Contours.Angle, Contours.PointAmount * sizeof(float));
		if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (Canny.Data != NULL)			free(Canny.Data);
			if (RowCopy != NULL)			free(RowCopy);
			if (PointX != NULL)				free(PointX);
			if (PointY != NULL)				free(PointY);
			if (Angle != NULL)				free(Angle);
			if (Status != TM_STATUS_OK)
			{
				if (Contours.PosX != NULL)		free(Contours.PosX);
				if (Contours.PosY != NULL)		free(Contours.PosY);
				if (Contours.Angle != NULL)		free(Contours.Angle);
			}
			return Status;
		}
	}
	//	保留未旋转时的特征点的边界范围，以便后续做Overlap时方便。
	int Left = Width, Right = -1, Top = Height, Bottom = -1;
	for (int Y = 0; Y < Contours.PointAmount; Y++)
	{
		//	获取有效点的坐标范围
		if (Left > (int)Contours.PosX[Y])			Left = (int)Contours.PosX[Y];
		if (Top > (int)Contours.PosY[Y])			Top = (int)Contours.PosY[Y];
		if (Right < (int)Contours.PosX[Y])			Right = (int)Contours.PosX[Y];
		if (Bottom < (int)Contours.PosY[Y])			Bottom = (int)Contours.PosY[Y];
	}
	//	设置范围
	Contours.Rect.Left = Left;
	Contours.Rect.Top = Top;
	Contours.Rect.Right = Right;
	Contours.Rect.Bottom = Bottom;
	//FreeMemory:
	if (Canny.Data != NULL)			free(Canny.Data);
	if (RowCopy != NULL)			free(RowCopy);
	if (PointX != NULL)				free(PointX);
	if (PointY != NULL)				free(PointY);
	if (Angle != NULL)				free(Angle);
	if (Status != TM_STATUS_OK)
	{
		if (Contours.PosX != NULL)		free(Contours.PosX);
		if (Contours.PosY != NULL)		free(Contours.PosY);
		if (Contours.Angle != NULL)		free(Contours.Angle);
	}
	return Status;
}





/// 创建模型轮廓信息，和Halcon接口一致，同时也为后续的其他角度的边缘信息获取提供了基础
int PMAlignTool::IM_Create_Shape_Model_Contours(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours)
{
	int Status = TM_STATUS_OK;
	HBitmap Canny;
	int Width = Template.Width, Height = Template.Height, Stride = Template.Stride, Amount = 0;
	bool HasMask = (Mask.Data != NULL);
	float *PointX = NULL, *PointY = NULL, *Angle = NULL;
	Canny.Width = Width, Canny.Height = Height, Canny.Stride = Stride;
	Canny.Data = (unsigned char *)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if ((Canny.Data == NULL) || (RowCopy == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	//Status = TM_Canny(TemplateB.Data, Canny.Data, Width, Height, Stride, LowThreshold, HighThreshold);
	//////zhangyuandebugtest
	//
	//if (Status != TM_STATUS_OK) {
	//	//
	//	if (Canny.Data != NULL)			free(Canny.Data);
	//	if (RowCopy != NULL)			free(RowCopy);
	//	if (PointX != NULL)				free(PointX);
	//	if (PointY != NULL)				free(PointY);
	//	if (Angle != NULL)				free(Angle);
	//	if (Status != TM_STATUS_OK)
	//	{
	//		if (Contours.PosX != NULL)		free(Contours.PosX);
	//		if (Contours.PosY != NULL)		free(Contours.PosY);
	//		if (Contours.Angle != NULL)		free(Contours.Angle);
	//	}
	//	return Status;
	//}


	cv::Mat srcmat(Height, Width, CV_8UC1, TemplateB.Data, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny.Data, Stride);
	cv::Canny(srcmat, cannymat, LowThreshold, HighThreshold, 3, true);

	Thiningzhangyuan(cannymat);


	//	清除掉小于最小组件尺寸的组件（MinComponentSize为0或1时该函数不会有什么动作的）
	Status = TM_ClearComponentLessThanSpecificSize(Canny.Data, Canny.Data, Width, Height, Stride, MinComponentSize);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}



	//	获取亚像素精度的坐标
	Status = TM_GetSubPixelPos(Template.Data, Canny.Data, Width, Height, Stride, PointX, PointY, Angle, Amount);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	memset(&Contours, 0, sizeof(Contours));
	Contours.PointAmount = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					Contours.PointAmount++;
				}
			}
		}
	}
	//	如果这个时候没有提取到任何的特征信息，那么就说明我们的参数配置不合理，返回错误
	if (Contours.PointAmount == 0)
	{
		Status = TM_STATUS_SM_NOTENOUGHFEATURES;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	//	分配合适的内存
	Contours.Width = Width, Contours.Height = Height;
	Contours.PosX = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.PosY = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.Angle = (float *)malloc(Contours.PointAmount * sizeof(float));
	if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	获取特征点的位置和在原图中的梯度角度信息
	{
		unsigned char *First = RowCopy;
		unsigned char *Second = RowCopy + (Width + 2);
		unsigned char *Third = RowCopy + (Width + 2) * 2;

		memcpy(Second, Template.Data, 1);
		memcpy(Second + 1, Template.Data, Width);												//	拷贝数据到中间位置
		memcpy(Second + (Width + 1), Template.Data + (Width - 1), 1);
		memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
		memcpy(Third, Template.Data + Stride, 1);												//	拷贝第二行数据
		memcpy(Third + 1, Template.Data + Stride, Width);
		memcpy(Third + (Width + 1), Template.Data + Stride + (Width - 1), 1);

		for (int Y = 0, Index = 0, Pos = 0; Y < Height; Y++)
		{
			unsigned char *LinePC = Canny.Data + Y * Stride;
			unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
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
				memcpy(Third, Template.Data + (Y + 1) * Stride, 1);
				memcpy(Third + 1, Template.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + (Width + 1), Template.Data + (Y + 1) * Stride + (Width - 1), 1);
			}

			for (int X = 0; X < Width; X++)
			{
				if (LinePC[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
				{
					//	如果没有蒙版或者蒙版值大于127
					if ((HasMask == false) || (LinePM[X] > 127))
					{
						//	使用了简单的Sobel算法进行边缘梯度的检测
						int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
						int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
						Contours.PosX[Index] = PointX[Pos];			//	X
						Contours.PosY[Index] = PointY[Pos];			//	Y
																	//	使用的Opencv的快速版本fastatan2函数，返回的角度范围是[0,360]度,无论是基于夹角余弦的还是基于归一化梯度的，都可以借用这个角度
						Contours.Angle[Index] = TM_Atan2((float)DeriY, (float)DeriX);// Angle[Pos];			// TM_Atan2(DeriY, DeriX);	
						Index++;
					}
					Pos++;
				}
			}
		}
	}

	//	防止溢出，以及减少数据计算量
	int MaxAmount = Contours.PointAmount, PointAmount = Contours.PointAmount;

	if (Optimization == TM_Optimization_Point_Reduction_None)			//	全部保留
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个
	}
	else if (Optimization == TM_Optimization_Point_Reduction_High)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 4, 128), MaxAmount));			//	取1/16取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Medium)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), MaxAmount));			//	取1/8取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Low)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 2, 128), MaxAmount));			//	取1/4取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Auto)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), 1028));			//	取1/8取样点
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 500), 1028));
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	全部保留

	}

	//	提取后的结果和原始分配的资源不匹配，则可以重新分配资源以减少对内存的占用
	if (Contours.PointAmount != PointAmount)
	{
		Contours.PointAmount = PointAmount;
		Contours.PosX = (float *)realloc(Contours.PosX, Contours.PointAmount * sizeof(float));
		Contours.PosY = (float *)realloc(Contours.PosY, Contours.PointAmount * sizeof(float));
		Contours.Angle = (float *)realloc(Contours.Angle, Contours.PointAmount * sizeof(float));
		if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (Canny.Data != NULL)			free(Canny.Data);
			if (RowCopy != NULL)			free(RowCopy);
			if (PointX != NULL)				free(PointX);
			if (PointY != NULL)				free(PointY);
			if (Angle != NULL)				free(Angle);
			if (Status != TM_STATUS_OK)
			{
				if (Contours.PosX != NULL)		free(Contours.PosX);
				if (Contours.PosY != NULL)		free(Contours.PosY);
				if (Contours.Angle != NULL)		free(Contours.Angle);
			}
			return Status;
		}
	}
	//	保留未旋转时的特征点的边界范围，以便后续做Overlap时方便。
	int Left = Width, Right = -1, Top = Height, Bottom = -1;
	for (int Y = 0; Y < Contours.PointAmount; Y++)
	{
		//	获取有效点的坐标范围
		if (Left > (int)Contours.PosX[Y])			Left = (int)Contours.PosX[Y];
		if (Top > (int)Contours.PosY[Y])			Top = (int)Contours.PosY[Y];
		if (Right < (int)Contours.PosX[Y])			Right = (int)Contours.PosX[Y];
		if (Bottom < (int)Contours.PosY[Y])			Bottom = (int)Contours.PosY[Y];
	}
	//	设置范围
	Contours.Rect.Left = Left;
	Contours.Rect.Top = Top;
	Contours.Rect.Right = Right;
	Contours.Rect.Bottom = Bottom;
	//FreeMemory:
	if (Canny.Data != NULL)			free(Canny.Data);
	if (RowCopy != NULL)			free(RowCopy);
	if (PointX != NULL)				free(PointX);
	if (PointY != NULL)				free(PointY);
	if (Angle != NULL)				free(Angle);
	if (Status != TM_STATUS_OK)
	{
		if (Contours.PosX != NULL)		free(Contours.PosX);
		if (Contours.PosY != NULL)		free(Contours.PosY);
		if (Contours.Angle != NULL)		free(Contours.Angle);
	}
	return Status;
}


/// 创建模型轮廓信息，和Halcon接口一致，同时也为后续的其他角度的边缘信息获取提供了基础
int PMAlignTool::IM_Create_Shape_Model_Contours_Level0(HBitmap Template, HBitmap TemplateB, HBitmap Mask, HBitmap Canny, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours)
{
	int Status = TM_STATUS_OK;
	int Width = Template.Width, Height = Template.Height, Stride = Template.Stride, Amount = 0;
	bool HasMask = (Mask.Data != NULL);
	float *PointX = NULL, *PointY = NULL, *Angle = NULL;

	//HBitmap Canny;
	//Canny.Width = Width, Canny.Height = Height, Canny.Stride = Stride;
	//Canny.Data = (unsigned char *)malloc(Height * Stride * sizeof(unsigned char));
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3);
	if ((Canny.Data == NULL) || (RowCopy == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	//cv::Mat srcmat(Height, Width, CV_8UC1, TemplateB.Data, Stride);
	//cv::Mat cannymat(Height, Width, CV_8UC1, Canny.Data, Stride);
	//cv::Canny(srcmat, cannymat, LowThreshold, HighThreshold, 3, true);
	//Thiningzhangyuan(cannymat);


	//	清除掉小于最小组件尺寸的组件（MinComponentSize为0或1时该函数不会有什么动作的）
	Status = TM_ClearComponentLessThanSpecificSize(Canny.Data, Canny.Data, Width, Height, Stride, MinComponentSize);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}



	//	获取亚像素精度的坐标
	Status = TM_GetSubPixelPos(Template.Data, Canny.Data, Width, Height, Stride, PointX, PointY, Angle, Amount);
	if (Status != TM_STATUS_OK) {
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	memset(&Contours, 0, sizeof(Contours));
	Contours.PointAmount = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					Contours.PointAmount++;
				}
			}
		}
	}
	//	如果这个时候没有提取到任何的特征信息，那么就说明我们的参数配置不合理，返回错误
	if (Contours.PointAmount == 0)
	{
		Status = TM_STATUS_SM_NOTENOUGHFEATURES;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}

	//	分配合适的内存
	Contours.Width = Width, Contours.Height = Height;
	Contours.PosX = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.PosY = (float *)malloc(Contours.PointAmount * sizeof(float));
	Contours.Angle = (float *)malloc(Contours.PointAmount * sizeof(float));
	if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			free(Canny.Data);
		if (RowCopy != NULL)			free(RowCopy);
		if (PointX != NULL)				free(PointX);
		if (PointY != NULL)				free(PointY);
		if (Angle != NULL)				free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		free(Contours.PosX);
			if (Contours.PosY != NULL)		free(Contours.PosY);
			if (Contours.Angle != NULL)		free(Contours.Angle);
		}
		return Status;
	}
	//	获取特征点的位置和在原图中的梯度角度信息
	{
		unsigned char *First = RowCopy;
		unsigned char *Second = RowCopy + (Width + 2);
		unsigned char *Third = RowCopy + (Width + 2) * 2;

		memcpy(Second, Template.Data, 1);
		memcpy(Second + 1, Template.Data, Width);												//	拷贝数据到中间位置
		memcpy(Second + (Width + 1), Template.Data + (Width - 1), 1);
		memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
		memcpy(Third, Template.Data + Stride, 1);												//	拷贝第二行数据
		memcpy(Third + 1, Template.Data + Stride, Width);
		memcpy(Third + (Width + 1), Template.Data + Stride + (Width - 1), 1);

		for (int Y = 0, Index = 0, Pos = 0; Y < Height; Y++)
		{
			unsigned char *LinePC = Canny.Data + Y * Stride;
			unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Stride;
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
				memcpy(Third, Template.Data + (Y + 1) * Stride, 1);
				memcpy(Third + 1, Template.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + (Width + 1), Template.Data + (Y + 1) * Stride + (Width - 1), 1);
			}

			for (int X = 0; X < Width; X++)
			{
				if (LinePC[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
				{
					//	如果没有蒙版或者蒙版值大于127
					if ((HasMask == false) || (LinePM[X] > 127))
					{
						//	使用了简单的Sobel算法进行边缘梯度的检测
						int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
						int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
						Contours.PosX[Index] = PointX[Pos];			//	X
						Contours.PosY[Index] = PointY[Pos];			//	Y
																	//	使用的Opencv的快速版本fastatan2函数，返回的角度范围是[0,360]度,无论是基于夹角余弦的还是基于归一化梯度的，都可以借用这个角度
						Contours.Angle[Index] = TM_Atan2((float)DeriY, (float)DeriX);// Angle[Pos];			// TM_Atan2(DeriY, DeriX);	
						Index++;
					}
					Pos++;
				}
			}
		}
	}

	//	防止溢出，以及减少数据计算量
	int MaxAmount = Contours.PointAmount, PointAmount = Contours.PointAmount;

	if (Optimization == TM_Optimization_Point_Reduction_None)			//	全部保留
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个
	}
	else if (Optimization == TM_Optimization_Point_Reduction_High)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 4, 128), MaxAmount));			//	取1/16取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Medium)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), MaxAmount));			//	取1/8取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Low)
	{
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 2, 128), MaxAmount));			//	取1/4取样点
	}
	else if (Optimization == TM_Optimization_Point_Reduction_Auto)
	{
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), 1028));			//	取1/8取样点
		TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), 1028));
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个

	}

	//	提取后的结果和原始分配的资源不匹配，则可以重新分配资源以减少对内存的占用
	if (Contours.PointAmount != PointAmount)
	{
		Contours.PointAmount = PointAmount;
		Contours.PosX = (float *)realloc(Contours.PosX, Contours.PointAmount * sizeof(float));
		Contours.PosY = (float *)realloc(Contours.PosY, Contours.PointAmount * sizeof(float));
		Contours.Angle = (float *)realloc(Contours.Angle, Contours.PointAmount * sizeof(float));
		if ((Contours.PosX == NULL) || (Contours.PosY == NULL) || (Contours.Angle == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (Canny.Data != NULL)			free(Canny.Data);
			if (RowCopy != NULL)			free(RowCopy);
			if (PointX != NULL)				free(PointX);
			if (PointY != NULL)				free(PointY);
			if (Angle != NULL)				free(Angle);
			if (Status != TM_STATUS_OK)
			{
				if (Contours.PosX != NULL)		free(Contours.PosX);
				if (Contours.PosY != NULL)		free(Contours.PosY);
				if (Contours.Angle != NULL)		free(Contours.Angle);
			}
			return Status;
		}
	}
	//	保留未旋转时的特征点的边界范围，以便后续做Overlap时方便。
	int Left = Width, Right = -1, Top = Height, Bottom = -1;
	for (int Y = 0; Y < Contours.PointAmount; Y++)
	{
		//	获取有效点的坐标范围
		if (Left > (int)Contours.PosX[Y])			Left = (int)Contours.PosX[Y];
		if (Top > (int)Contours.PosY[Y])			Top = (int)Contours.PosY[Y];
		if (Right < (int)Contours.PosX[Y])			Right = (int)Contours.PosX[Y];
		if (Bottom < (int)Contours.PosY[Y])			Bottom = (int)Contours.PosY[Y];
	}
	//	设置范围
	Contours.Rect.Left = Left;
	Contours.Rect.Top = Top;
	Contours.Rect.Right = Right;
	Contours.Rect.Bottom = Bottom;
	//FreeMemory:
	//if (Canny.Data != NULL)			free(Canny.Data);
	if (RowCopy != NULL)			free(RowCopy);
	if (PointX != NULL)				free(PointX);
	if (PointY != NULL)				free(PointY);
	if (Angle != NULL)				free(Angle);
	if (Status != TM_STATUS_OK)
	{
		if (Contours.PosX != NULL)		free(Contours.PosX);
		if (Contours.PosY != NULL)		free(Contours.PosY);
		if (Contours.Angle != NULL)		free(Contours.Angle);
	}
	return Status;
}





int PMAlignTool::TM_GetSubPixelPos(unsigned char *Src, unsigned char *Canny, int Width, int Height, int Stride, float *&PointX, float *&PointY, float *&Angle, int &Amount)
{
	//////zhangyuandebugtest
	cv::Mat srcmat(Height, Width, CV_8UC1, Src, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny, Stride);



	int Channel = Stride / Width;
	if ((Src == NULL) || (Canny == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_INVALIDPARAMETER;
	int Status = TM_STATUS_OK;

	PointX = NULL, PointY = NULL, Angle == NULL;		//	需要的内存变量提前声明
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned char));
	//	梯度的幅值，这里由于后续的亚像素计算需要高精度，因此需要用float类型来保存开平方的幅值
	float *Magnitude = (float *)malloc(Stride * Height * sizeof(float));




	cv::Mat Magnitudemat(Height, Width, CV_32FC1, Magnitude, Stride * 4);




	if ((RowCopy == NULL) || (Magnitude == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Magnitude != NULL)		std::free(Magnitude);
		if (PointX != NULL) { std::free(PointX);	PointX = NULL; }
		if (PointY != NULL) { std::free(PointY);	PointY = NULL; }
		if (Angle != NULL) { std::free(Angle);	Angle = NULL; }
		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	std::memcpy(Second + Width + 1, Src + Width - 1, 1);
	std::memcpy(First, Second, Width + 2);												//	第一行和第二行一样
	std::memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, Width + 2);
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			std::memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}

		for (int X = 0; X < Width; X++)
		{
			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			//	计算严格意义的幅值
			LinePM[X] = sqrtf(DeriX * DeriX + DeriY * DeriY + 0.0f);
		}
	}






	//	计算Canny中有效的特征点数量
	Amount = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePC = Canny + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePC[X] == 255)		Amount++;
		}
	}
	//	特征点数量为0，返回错误代码，这个也就没法继续去匹配了
	if (Amount == 0)
	{
		Status = TM_STATUS_SM_NOTENOUGHFEATURES;
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Magnitude != NULL)	std::free(Magnitude);
		if (PointX != NULL) { std::free(PointX);	PointX = NULL; }
		if (PointY != NULL) { std::free(PointY);	PointY = NULL; }
		if (Angle != NULL) { std::free(Angle);	Angle = NULL; }
		return Status;
	}
	PointX = (float *)malloc(Amount * sizeof(float));
	PointY = (float *)malloc(Amount * sizeof(float));
	Angle = (float *)malloc(Amount * sizeof(float));
	if ((PointX == NULL) || (PointY == NULL) || (Angle == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (RowCopy != NULL)	std::free(RowCopy);
		if (Magnitude != NULL)	std::free(Magnitude);
		if (PointX != NULL) { std::free(PointX);	PointX = NULL; }
		if (PointY != NULL) { std::free(PointY);	PointY = NULL; }
		if (Angle != NULL) { std::free(Angle);	Angle = NULL; }
		return Status;
	}

	float NeighbourMag[9], Temp[9];
	int Index = 0;
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePC = Canny + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			if (LinePC[X] == 255)
			{
				//zhangyuantest
				//判断当前点八邻域内的轮廓点位置
				int X_ = X;
				int Y_ = Y;
				//
				//if (X != 0 &&
				//	X != Width - 1 &&
				//	Y != 0 &&
				//	Y != Height - 1) {
				//	int Top = Y - 1;
				//	int Bottom = Y + 1;
				//	int Left = X - 1 ;
				//	int Right = X + 1 ;
				//	//
				//	int flag0 = Canny[Top * Stride + Left];
				//	int flag1 = Canny[Top * Stride + X];
				//	int flag2 = Canny[Top * Stride + Right];
				//	int flag3 = Canny[Y * Stride + Left];
				//	int flag5 = Canny[Y * Stride + Right];
				//	int flag6 = Canny[Bottom * Stride + Left];
				//	int flag7 = Canny[Bottom * Stride + X];
				//	int flag8 = Canny[Bottom * Stride + Right];
				//	//
				//	if ((flag0|| flag1 || flag2) && !(flag6 || flag7 || flag8)&& !(flag3 || flag5)) {
				//		Y_ -= 1;
				//	}
				//	if (!(flag0 || flag1 || flag2) && (flag6 || flag7 || flag8) && !(flag3 || flag5)) {
				//		Y_ += 1;
				//	}
				//	if ((flag0 || flag3 || flag6) && !(flag2 || flag5 || flag8) && !(flag1 || flag7)) {
				//		X_ -= 1;
				//	}
				//	if (!(flag0 || flag3 || flag6) && (flag2 || flag5 || flag8) && !(flag1 || flag7)) {
				//		X_ += 1;
				//	}
				//}

				//
				int Top = Y_ - 1 >= 0 ? Y_ - 1 : Y_;
				int Bottom = Y_ + 1 < Height ? Y_ + 1 : Y_;
				int Left = X_ - 1 >= 0 ? X_ - 1 : X_;
				int Right = X_ + 1 < Width ? X + 1 : X_;
				//
				NeighbourMag[0] = Magnitude[Top * Stride + Left];
				NeighbourMag[1] = Magnitude[Top * Stride + X];
				NeighbourMag[2] = Magnitude[Top * Stride + Right];
				NeighbourMag[3] = Magnitude[Y * Stride + Left];
				NeighbourMag[4] = Magnitude[Y * Stride + X];
				NeighbourMag[5] = Magnitude[Y * Stride + Right];
				NeighbourMag[6] = Magnitude[Bottom * Stride + Left];
				NeighbourMag[7] = Magnitude[Bottom * Stride + X];
				NeighbourMag[8] = Magnitude[Bottom * Stride + Right];
				TM_Get2ndFacetModelIn3x3(NeighbourMag, Temp);

				// Hessian eigen vector 
				float Eigvec[2][2], Eigval[2];
				TM_Eigenvals(Temp, Eigval, Eigvec);
				float T = 0.0f, Ny = Eigvec[0][0], Nx = Eigvec[0][1];
				if (Eigval[0] < 0.0f)                // && Eigval[1] > 0.0f
				{
					float Rx = Temp[1];
					float Ry = Temp[2];
					float Rxy = Temp[4];
					float Rxx = Temp[3] * 2.0f;
					float Ryy = Temp[5] * 2.0f;
					//
					float denominator = Rxx * Nx * Nx + 2.0f * Rxy * Nx * Ny + Ryy * Ny * Ny;
					if (fabs(denominator) < Accurateness) {
						T = 0.0f;  // 或者其他处理方式，避免数值不稳定
						//
						cannymat.at<uchar>(Y, X) = 0;
						continue;
					}
					else {
						T = -(Rx * Nx + Ry * Ny) / denominator;
					}
				}
				float Px = Nx * T, Py = Ny * T;
				//	保存向量的坐标和角度【归一化到0到PI之间】
				Angle[Index] = insmathobject.normalizeAngle_0PI(TM_Atan2(Nx, -Ny));		//	这里的Nx,Ny源代码是写反了的		vector2angle(ny, nx);
				PointX[Index] = (float)X_;
				PointY[Index] = (float)Y_;
				//PointX[Index] = (float)X_ + 0.5;
				//PointY[Index] = (float)Y_ + 0.5;
				//
				if (
					//(TM_AbsF(Px) <= 1.0f || TM_AbsF(Py) <= 1.0f) &&
					(TM_AbsF(Px) < 1.0f && TM_AbsF(Py) < 1.0f))
				{
					PointX[Index] += Px;
					PointY[Index] += Py;
					Index++;
				}
				else {
					cannymat.at<uchar>(Y, X) = 0;
				}
			}
		}
	}


	//
	Amount = Index;
	//FreeMemory:
	if (RowCopy != NULL)		std::free(RowCopy);
	if (Magnitude != NULL)		std::free(Magnitude);
	//	状态不为0，则表示前面某个步骤有错误，那么如果下面的内存对象已经分配了内存，则需要释放他们
	if (Status != TM_STATUS_OK)
	{
		if (PointX != NULL) { std::free(PointX);	PointX = NULL; }
		if (PointY != NULL) { std::free(PointY);	PointY = NULL; }
		if (Angle != NULL) { std::free(Angle);	Angle = NULL; }
	}
	return Status;
}





/// 参考Opencv的LineMod算法,这个算法比较慢，但取样的点空间分布比较均匀
int PMAlignTool::TM_Shape_SelectScatteredFeatures_Linemod(float *PosX, float *PosY, float *Angle, int &Amount, int Num_Features)
{
	int Status = TM_STATUS_OK;
	if (Amount > Num_Features)		//	大于才需要处理
	{
		//	分配临时内存
		float *NewPosX = (float *)malloc(Amount * sizeof(float));
		float *NewPosY = (float *)malloc(Amount * sizeof(float));
		float *NewAngle = (float *)malloc(Amount * sizeof(float));
		if ((NewPosX == NULL) || (NewPosY == NULL) || (NewAngle == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (NewPosX != NULL)		free(NewPosX);
			if (NewPosY != NULL)		free(NewPosY);
			if (NewAngle != NULL)		free(NewAngle);
		}
		bool First_Select = true;
		int CurrentIndex = 0, Index = 0;
		float Distance = (float)Amount / Num_Features + 1;
		float Dist = Distance * Distance;
		//	是否要考虑加入某个条件以防止异常的数据导致这个循环变为死循环呢？
		while (true)
		{
			bool Keep = true;
			//	遍历已经加入到候选点里的数据，然后计算这些数据和下一个候选点的距离
			//	如果这个距离都大于Dist，则说明下一个候选点是个有效的点，加入到列表中
			for (int Y = 0; (Y < Index) && Keep == true; Y++)
			{
				float DiffX = NewPosX[Y] - PosX[CurrentIndex];
				float DiffY = NewPosY[Y] - PosY[CurrentIndex];
				Keep = (DiffX * DiffX + DiffY * DiffY) >= Dist;
			}
			//	当第一次执行时，Keep肯定为true(上面那个Y循环是没有执行的），所以第一个点就是原始数据的第一个点
			//	把候选点加入到列表中
			if (Keep == true)
			{
				NewPosX[Index] = PosX[CurrentIndex];
				NewPosY[Index] = PosY[CurrentIndex];
				NewAngle[Index] = Angle[CurrentIndex];
				Index++;
			}
			//	处理下一个候选点
			CurrentIndex++;
			//	如果已经处理到了最后一个点，则回滚到起点，同时减少距离的要求
			if (CurrentIndex == Amount)
			{
				bool NumOk = Index >= Num_Features;
				if (First_Select == true)
				{
					//	我们不想第一次循环结果就OK
					if (NumOk == true)
					{
						Index = 0;
						CurrentIndex = 0;
						Distance += 1.0f;
						Dist = Distance * Distance;
						continue;
					}
					else
					{
						First_Select = false;
					}
				}
				//	重新开始，放松距离需求
				CurrentIndex = 0;
				Distance -= 1.0f;
				Dist = Distance * Distance;
				if ((NumOk == true) || (Distance < 3))
				{
					break;
				}
			}
		}
		//	复制有效的数据至原始内存，这里也有可能最终没有Num_Features个元素，所以拷贝Index个元素
		memcpy(PosX, NewPosX, Index * sizeof(float));
		memcpy(PosY, NewPosY, Index * sizeof(float));
		memcpy(Angle, NewAngle, Index * sizeof(float));
		Amount = Index;
		//FreeMemory:
		if (NewPosX != NULL)		free(NewPosX);
		if (NewPosY != NULL)		free(NewPosY);
		if (NewAngle != NULL)		free(NewAngle);
	}
	return Status;
}








//	计算自动对比度参数，用于形状模型
//	将再计算Canny算子的过程中，经过非极大值抑制后的梯度图像利用Otsu算法算出一个阈值，将其作为一个高阈值TH，高阈值的一半作为低阈值TL。
int  PMAlignTool::TM_GetAutoContrast(HBitmap Template, int &Contrast)
{
	unsigned char *Src = Template.Data;
	int Width = Template.Width, Height = Template.Height, Stride = Template.Stride;
	int Channel = Stride / Width;
	if ((Src == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_INVALIDPARAMETER;

	int Status = TM_STATUS_OK;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned short));			//	后续Magnitude扩展需要，所以定义为unsigned short类型
	signed short *Dx = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	x方形的梯度，注意有负值
	signed short *Dy = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	y方向的梯度，注意有负值
	unsigned short *Magnitude = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));		//	幅值

	if ((RowCopy == NULL) || (Dx == NULL) || (Dy == NULL) || (Magnitude == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Dx != NULL)				std::free(Dx);
		if (Dy != NULL)				std::free(Dy);
		if (Magnitude != NULL)		std::free(Magnitude);
		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	std::memcpy(Second, Src, 1);
	std::memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	std::memcpy(Second + Width + 1, Src + Width - 1, 1);

	std::memcpy(First, Second, Width + 2);												//	第一行和第二行一样

	std::memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	std::memcpy(Third + 1, Src + Stride, Width);
	std::memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	int BlockSize = 16, Block = Width / BlockSize;

	for (int Y = 0; Y < Height; Y++)
	{
		signed short *LinePX = Dx + Y * Stride;
		signed short *LinePY = Dy + Y * Stride;
		unsigned short *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			std::memcpy(Third, Second, Width + 2);
		}
		else
		{
			std::memcpy(Third, Src + (Y + 1) * Stride, 1);
			std::memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			std::memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}
		for (int X = 0; X < Block * BlockSize; X += BlockSize)
		{
			__m128i FirstP0 = _mm_loadu_si128((__m128i *)(First + X));
			__m128i FirstP1 = _mm_loadu_si128((__m128i *)(First + X + 1));
			__m128i FirstP2 = _mm_loadu_si128((__m128i *)(First + X + 2));

			__m128i SecondP0 = _mm_loadu_si128((__m128i *)(Second + X));
			__m128i SecondP2 = _mm_loadu_si128((__m128i *)(Second + X + 2));

			__m128i ThirdP0 = _mm_loadu_si128((__m128i *)(Third + X));
			__m128i ThirdP1 = _mm_loadu_si128((__m128i *)(Third + X + 1));
			__m128i ThirdP2 = _mm_loadu_si128((__m128i *)(Third + X + 2));

			__m128i LowX1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, FirstP0), _mm_set1_epi8(-1));
			__m128i HighX1 = _mm_maddubs_epi16(_mm_unpackhi_epi8(ThirdP0, FirstP0), _mm_set1_epi8(-1));

			__m128i LowX2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(SecondP2, SecondP0), _mm_set1_epi16(2 | (-2 << 8)));
			__m128i HighX2 = _mm_maddubs_epi16(_mm_unpackhi_epi8(SecondP2, SecondP0), _mm_set1_epi16(2 | (-2 << 8)));

			__m128i LowX3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP2, FirstP2), _mm_set1_epi8(1));
			__m128i HighX3 = _mm_maddubs_epi16(_mm_unpackhi_epi8(ThirdP2, FirstP2), _mm_set1_epi8(1));

			__m128i LowY1 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP0, FirstP2), _mm_set1_epi8(1));
			__m128i HighY1 = _mm_maddubs_epi16(_mm_unpackhi_epi8(FirstP0, FirstP2), _mm_set1_epi8(1));

			__m128i LowY2 = _mm_maddubs_epi16(_mm_unpacklo_epi8(FirstP1, ThirdP1), _mm_set1_epi16(2 | (-2 << 8)));
			__m128i HighY2 = _mm_maddubs_epi16(_mm_unpackhi_epi8(FirstP1, ThirdP1), _mm_set1_epi16(2 | (-2 << 8)));

			__m128i LowY3 = _mm_maddubs_epi16(_mm_unpacklo_epi8(ThirdP0, ThirdP2), _mm_set1_epi8(-1));
			__m128i HighY3 = _mm_maddubs_epi16(_mm_unpackhi_epi8(ThirdP0, ThirdP2), _mm_set1_epi8(-1));

			__m128i LowX = _mm_add_epi16(_mm_add_epi16(LowX1, LowX2), LowX3);
			__m128i HighX = _mm_add_epi16(_mm_add_epi16(HighX1, HighX2), HighX3);
			__m128i LowY = _mm_add_epi16(_mm_add_epi16(LowY1, LowY2), LowY3);
			__m128i HighY = _mm_add_epi16(_mm_add_epi16(HighY1, HighY2), HighY3);

			_mm_storeu_si128((__m128i *)(LinePX + X), LowX);
			_mm_storeu_si128((__m128i *)(LinePX + X + 8), HighX);
			_mm_storeu_si128((__m128i *)(LinePY + X), LowY);
			_mm_storeu_si128((__m128i *)(LinePY + X + 8), HighY);

			__m128i LowXYL = _mm_unpacklo_epi16(LowX, LowY);
			__m128i LowXYH = _mm_unpackhi_epi16(LowX, LowY);
			__m128i HighXYL = _mm_unpacklo_epi16(HighX, HighY);
			__m128i HighXYH = _mm_unpackhi_epi16(HighX, HighY);
			_mm_storeu_si128((__m128i *)(LinePM + X), _mm_packus_epi32(_mm_madd_epi16(LowXYL, LowXYL), _mm_madd_epi16(LowXYH, LowXYH)));		//	做了近似，超出的部分裁剪，不过能有超出的吗？
			_mm_storeu_si128((__m128i *)(LinePM + X + 8), _mm_packus_epi32(_mm_madd_epi16(HighXYL, HighXYL), _mm_madd_epi16(HighXYH, HighXYH)));

		}
		for (int X = Block * BlockSize; X < Width; X++)
		{
			int Gx = First[X + 2] - First[X] + (Second[X + 2] - Second[X]) * 2 + Third[X + 2] - Third[X];
			int Gy = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePX[X] = Gx;	LinePY[X] = Gy;
			LinePM[X] = TM_ClampI(Gx * Gx + Gy * Gy, 0, 65535);
		}
	}


	{			//	用个括号可以解决变量相同引起的烦恼

		const int CANNY_SHIFT = 15;
		const int TG22 = (int)(0.4142135623730950488016887242097 * (1 << CANNY_SHIFT) + 0.5);	//	tan(22.5)


		unsigned short *First = (unsigned short *)RowCopy;
		unsigned short *Second = (unsigned short *)RowCopy + Width + 2;
		unsigned short *Third = (unsigned short *)RowCopy + (Width + 2) * 2;

		std::memcpy(Second, Magnitude, sizeof(unsigned short));
		std::memcpy(Second + 1, Magnitude, Width * sizeof(unsigned short));													//	拷贝数据到中间位置
		std::memcpy(Second + Width + 1, Magnitude + Width - 1, sizeof(unsigned short));

		std::memcpy(First, Second, (Width + 2) * sizeof(unsigned short));													//	第一行和第二行一样

		std::memcpy(Third, Magnitude + Stride, sizeof(unsigned short));													//	拷贝第二行数据
		std::memcpy(Third + 1, Magnitude + Stride, Width * sizeof(unsigned short));
		std::memcpy(Third + Width + 1, Magnitude + Stride + Width - 1, sizeof(unsigned short));

		for (int Y = 0; Y < Height; Y++)
		{
			signed short *LinePX = Dx + Y * Stride;
			signed short *LinePY = Dy + Y * Stride;
			unsigned short *LinePD = Magnitude + Y * Stride;
			if (Y != 0)
			{
				unsigned short *Temp = First; First = Second; Second = Third; Third = Temp;
			}
			if (Y == Height - 1)
			{
				std::memcpy(Third, Second, (Width + 2) * sizeof(unsigned short));
			}
			else
			{
				std::memcpy(Third, Magnitude + (Y + 1) * Stride, sizeof(unsigned short));
				std::memcpy(Third + 1, Magnitude + (Y + 1) * Stride, Width * sizeof(unsigned short));							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				std::memcpy(Third + Width + 1, Magnitude + (Y + 1) * Stride + Width - 1, sizeof(unsigned short));
			}
			//	非极值抑制可以和双阈值控制在同一个代码里处理

			{
				for (int X = 0; X < Width; X++)				//	E:\Opencv 3.0\opencv\sources\modules\imgproc\src\canny.cpp
				{
					int Current = Second[X + 1];						// 当前象素的梯度幅度

					int Gx = LinePX[X], Gy = LinePY[X];				// x，y方向导数
					int AbsGx = TM_Abs(Gx), AbsGy = TM_Abs(Gy) << CANNY_SHIFT;;

					int tg22x = AbsGx * TG22;
					if (AbsGy < tg22x)
					{
						if ((Current > Second[X]) && (Current >= Second[X + 2]))		//	注意这里只能有一个等于号，否则容易出现宽度为2的边缘
						{

						}
						else
						{
							LinePD[X] = 0;
						}
					}
					else
					{
						int tg67x = tg22x + (AbsGx << (CANNY_SHIFT + 1));
						if (AbsGy > tg67x)
						{
							if ((Current > First[X + 1]) && (Current >= Third[X + 1]))
							{

							}
							else
							{
								LinePD[X] = 0;
							}
						}
						else
						{
							int Flag = (Gx ^ Gy) < 0 ? -1 : 1;
							if ((Current > First[X + 1 + Flag]) && (Current >= Third[X + 1 - Flag]))
							{

							}
							else
							{
								LinePD[X] = 0;
							}
						}
					}
				}
			}
		}
	}

	////zytest
	cv::Mat imagetemplate(Template.Height, Template.Width, CV_8UC1, Template.Data);
	cv::Mat imageMagnitude(Template.Height, Template.Width, CV_16UC1, Magnitude);



	//	OSTU二值化数据
	double Histgram[65536] = { 0 };
	for (int Y = 0; Y < Height; Y++)
	{
		unsigned short *LinePS = Magnitude + Y * Stride;
		for (int X = 0; X < Width; X++)
		{
			Histgram[LinePS[X]]++;
		}
	}
	int MinValue = 0, MaxValue = 0;
	for (int Y = 0; Y < 65536; Y++)
	{
		if (Histgram[Y] != 0)
		{
			MinValue = Y;
			break;
		}
	}
	for (int Y = 65535; Y >= 0; Y--)
	{
		if (Histgram[Y] != 0)
		{
			MaxValue = Y;
			break;
		}
	}
	if (MaxValue == MinValue)
	{
		Contrast = MaxValue;
		return TM_STATUS_OK;
	}
	int PixelAmount = 0, PixelBack = 0, PixelFore = 0;
	int PixelIntegralBack = 0, PixelIntegralFore = 0, PixelIntegral = 0;

	for (int Y = MinValue; Y <= MaxValue; Y++)
	{
		PixelIntegral += Histgram[Y] * Y;
		PixelAmount += Histgram[Y];
	}
	float SigmaB = -1;
	for (int Y = MinValue; Y <= MaxValue; Y++)
	{
		PixelBack = PixelBack + Histgram[Y];
		PixelFore = PixelAmount - PixelBack;

		if (PixelBack == 0 || PixelFore == 0) continue; // 避免除零错误

		float OmegaBack = (float)PixelBack / PixelAmount;
		float OmegaFore = (float)PixelFore / PixelAmount;
		PixelIntegralBack += Histgram[Y] * Y;
		PixelIntegralFore = PixelIntegral - PixelIntegralBack;
		float MicroBack = (float)PixelIntegralBack / PixelBack;
		float MicroFore = (float)PixelIntegralFore / PixelFore;
		float Sigma = OmegaBack * OmegaFore * (MicroBack - MicroFore) * (MicroBack - MicroFore);
		if (Sigma > SigmaB)
		{
			SigmaB = Sigma;
			Contrast = Y;
		}
	}
	Contrast = (int)(sqrtf((float)Contrast) + 0.4999999f);
	if (Contrast == 0) {
		cv::Mat grad(Template.Height, Template.Width, CV_32FC1);
		TM_Edge_Sobel_Src_train(Template, grad.ptr<float>(0));
		cv::Mat imageMagnitude(Template.Height, Template.Width, CV_16UC1, Magnitude);
		//
		MinValue = 65535;
		for (int r = 0; r < Template.Height;r++) {
			for (int c = 0; c < Template.Width; c++) {
				if (grad.at<float>(r, c)>0 && grad.at<float>(r,c)< MinValue) {
					if (MinValue==0) {
						continue;
					}
					MinValue = grad.at<float>(r, c);
				}
			}
		}
		Contrast = MinValue;
	}
	//FreeMemory:
	if (RowCopy != NULL)	std::free(RowCopy);
	if (Dx != NULL)			std::free(Dx);
	if (Dy != NULL)			std::free(Dy);
	if (Magnitude != NULL)	std::free(Magnitude);
	return Status;

}








//	直接基于模板图像的尺寸自动确定金字塔的层数
int PMAlignTool::TM_GetAutoPyramidLevelS(HBitmap Template)
{
	int Level_Size = 0, Level_Std = 0;


	int Sep[14] = { 0, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768 };
	const int MinLen = 8;


	//int Sep[14] = { 0, 64,  128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768,60000,10000000};
	//const int MinLen = 64;


	//int Sep[14] = { 0, 16, 32, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768,60000};
	//const int MinLen = 16;

	//	Halcon里的金字塔层数如果短边小于等于8，那么层数一定是1，如果短边小于16，
	//	那么层数就介于1到2之间，短边小于32，层数介于2和3之间，依此类推
	//	8 * 200  1  8 * 2000 1  9 * 25  1	9 * 26  2
	//	10 * 19  1  10 * 20  2  11 * 19  1  11 * 20  2
	//	12 * 17  1  12 * 18  2  13 * 17  1  13 * 18  2
	//	14 * 15  1  14 * 16  2  15 * 15  1  15 * 16  2
	//	16 * 51  2  16 * 52  3  17 * 51  2  17 * 52  3
	//	后续发现Halcon的自动层数还和图片的内容有关，哭晕在厕所里了，算了，就这样
	//	他有可能会出现差一个像素，结果就差了一层金字塔的现象

	int Min = TM_Min(Template.Width, Template.Height);
	int Max = TM_Max(Template.Width, Template.Height);
	Level_Size = 10;
	if (Min <= MinLen)   // 短边小于等于8，返回值肯定就为1，注意这里有等于
	{
		Level_Size = 1;
	}
	else
	{
		// 用短边的值来确定范围，即是介于谁和谁之间
		for (int Y = 10; Y >= 0; Y--)
		{
			if ((Min >= Sep[Y]) && (Min < Sep[Y + 1]))
			{
				Level_Size = Y;
				break;
			}
		}
		// 用长边的值来确定具体的值，如果面积大于上一个界限的平方和，则加1
		if (Min * Max > (Sep[Level_Size + 1] - 1) *  (Sep[Level_Size + 1] - 1)) Level_Size++;
	}
	return Level_Size;
}





//	获取自动角度的值，原理是旋转最长边的变化像素为1个像素
float  PMAlignTool::TM_GetAutoAngleStep(HBitmap Template)
{
	float Radius = sqrtf(Template.Width * Template.Width + Template.Height * Template.Height + 0.0f) / 2;
	return 1.0f / Radius;			//	1.0 / (2 * PI * Radius) * 2 * PI  ---->  1 / 周长 * (一周长对应的弧度)
}












/// <summary>
/// 按照形状匹配最小尺度的数据要求，删除一些不必要的点，支持InPlace操作，这个尺度在这里被理解为连续的特征点数，本例采用了8领域的区域生长法
int PMAlignTool::TM_ClearComponentLessThanSpecificSize(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Amount)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)											return TM_STATUS_INVALIDPARAMETER;
	int Status = TM_STATUS_OK;

	if (Dest != Src)
		memcpy(Dest, Src, Height * Stride * sizeof(unsigned char));
	if ((Amount == 0) || (Amount == 1))		//	无需处理的
	{
		Status = TM_STATUS_OK;
	}
	else
	{
		int StartPos = 0, EndPos = 0;
		unsigned short *GrowQueueX = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned short *GrowQueueY = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));
		unsigned char *MagicFlag = (unsigned char *)calloc(Height * Stride, sizeof(unsigned char));
		if ((GrowQueueX == NULL) || (GrowQueueY == NULL) || (MagicFlag == NULL))
		{
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (GrowQueueX != NULL)	std::free(GrowQueueX);
			if (GrowQueueY != NULL)std::free(GrowQueueY);
			if (MagicFlag != NULL)	std::free(MagicFlag);
		}
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePS = Src + Y * Stride;
			unsigned char *LinePM = MagicFlag + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				//	是个特征点，而且这个点之前还没有被处理过
				if ((LinePS[X] == 255) && (LinePM[X] == 0))
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					//	标记这个点被处理过了
					LinePM[X] = 1;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];			//	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int Left = CurrentX - 1, Right = CurrentX + 1;	//	8邻域象素的坐标
						int Top = CurrentY - 1, Bottom = CurrentY + 1;
						if (Top >= 0)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Top * Stride + Left;			//	左上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;					//	这一点处理过了，这个算法其实就是区域生长非递归程序的变异
								}
							}
							int Index = Top * Stride + CurrentX;			//	上
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Top;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Top * Stride + Right;			//	右上角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Top;
									MagicFlag[Index] = 1;
								}
							}
						}

						if (Left >= 0)										//	左
						{
							int Index = CurrentY * Stride + Left;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Left;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Right < Width)									//	右
						{
							int Index = CurrentY * Stride + Right;
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = Right;
								GrowQueueY[EndPos] = CurrentY;
								MagicFlag[Index] = 1;
							}
						}
						if (Bottom < Height)									//	判断象素(xx，yy) 是否在图像内部
						{
							if (Left >= 0)
							{
								int Index = Bottom * Stride + Left;				//	左下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Left;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
							int Index = Bottom * Stride + CurrentX;				//	下
							if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
							{
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = Bottom;
								MagicFlag[Index] = 1;
							}
							if (Right < Width)
							{
								int Index = Bottom * Stride + Right;			//	右下角
								if ((Src[Index] == 255) && (MagicFlag[Index] == 0))
								{
									EndPos++;
									GrowQueueX[EndPos] = Right;
									GrowQueueY[EndPos] = Bottom;
									MagicFlag[Index] = 1;
								}
							}
						}
						StartPos++;
					}
					//	EndPos表示的就是连续的特征点数量，如果小于设定的值，则把这些特征点赋值为非特征点
					if (EndPos <= Amount)
					{
						for (int K = 0; K <= EndPos; K++)
						{
							Dest[GrowQueueY[K] * Stride + GrowQueueX[K]] = 0;
						}
					}
				}
			}
		}
		//FreeMemroy:
		if (GrowQueueX != NULL)	std::free(GrowQueueX);
		if (GrowQueueY != NULL)	std::free(GrowQueueY);
		if (MagicFlag != NULL)	std::free(MagicFlag);
	}
	return Status;
}






//	 Facet 亚像素计算，此部分代码摘选自github某个亚像素检测的算法，目前没找到具体的链接了
inline void PMAlignTool::TM_Get2ndFacetModelIn3x3(float *Mag, float *T)
{
	T[0] = (-Mag[0] + 2.0f * Mag[1] - Mag[2] + 2.0f * Mag[3] + 5.0f * Mag[4] + 2.0f * Mag[5] - Mag[6] + 2.0f * Mag[7] - Mag[8]) / 9.0f;
	T[1] = (-Mag[0] + Mag[2] - Mag[3] + Mag[5] - Mag[6] + Mag[8]) / 6.0f;
	T[2] = (Mag[6] + Mag[7] + Mag[8] - Mag[0] - Mag[1] - Mag[2]) / 6.0f;
	T[3] = (Mag[0] - 2.0f * Mag[1] + Mag[2] + Mag[3] - 2.0f * Mag[4] + Mag[5] + Mag[6] - 2.0f * Mag[7] + Mag[8]) / 6.0f;
	T[4] = (-Mag[0] + Mag[2] + Mag[6] - Mag[8]) / 4.0f;
	T[5] = (Mag[0] + Mag[1] + Mag[2] - 2.0f * (Mag[3] + Mag[4] + Mag[5]) + Mag[6] + Mag[7] + Mag[8]) / 6.0f;
}




inline void PMAlignTool::TM_Eigenvals(float *a, float Eigval[2], float Eigvec[2][2])
{
	//	derivatives
	//	fx = a[1], fy = a[2]
	//	fxy = a[4]
	//	fxx = 2 * a[3]
	//	fyy = 2 * a[5]
	float dfdrc = a[4];
	float dfdcc = a[3] * 2.0f;
	float dfdrr = a[5] * 2.0f;
	float theta, t, c, s, e1, e2, n1, n2; /* , phi; */

	//	Compute the eigenvalues and eigenvectors of the Hessian matrix. 
	if (dfdrc != 0.0f)
	{
		theta = 0.5f * (dfdcc - dfdrr) / dfdrc;
		t = 1.0f / (TM_AbsF(theta) + sqrtf(theta*theta + 1.0f));
		if (theta < 0.0) t = -t;
		c = 1.0f / sqrtf(t*t + 1.0f);
		s = t * c;
		e1 = dfdrr - t * dfdrc;
		e2 = dfdcc + t * dfdrc;
	}
	else
	{
		c = 1.0f;
		s = 0.0f;
		e1 = dfdrr;
		e2 = dfdcc;
	}
	n1 = c;
	n2 = -s;

	//	If the absolute value of an eigenvalue is larger than the other, put that
	//	eigenvalue into first position.  If both are of equal absolute value, put
	//	the negative one first. 
	if (fabs(e1) > fabs(e2))
	{
		Eigval[0] = e1;
		Eigval[1] = e2;
		Eigvec[0][0] = n1;
		Eigvec[0][1] = n2;
		Eigvec[1][0] = -n2;
		Eigvec[1][1] = n1;
	}
	else if (fabs(e1) < fabs(e2))
	{
		Eigval[0] = e2;
		Eigval[1] = e1;
		Eigvec[0][0] = -n2;
		Eigvec[0][1] = n1;
		Eigvec[1][0] = n1;
		Eigvec[1][1] = n2;
	}
	else
	{
		if (e1 < e2)
		{
			Eigval[0] = e1;
			Eigval[1] = e2;
			Eigvec[0][0] = n1;
			Eigvec[0][1] = n2;
			Eigvec[1][0] = -n2;
			Eigvec[1][1] = n1;
		}
		else
		{
			Eigval[0] = e2;
			Eigval[1] = e1;
			Eigvec[0][0] = -n2;
			Eigvec[0][1] = n1;
			Eigvec[1][0] = n1;
			Eigvec[1][1] = n2;
		}
	}
}













//【颗粒度版本】
int lowerPowerOfTwo(int num) {
	if (num <= 0) return 0; // 非正数无效

	// 找到小于等于 num 的最大 2^n
	int lowerPower = 1;
	while (lowerPower <= num / 2) {
		lowerPower *= 2;
	}
	return lowerPower;
}

int PMAlignTool::Create_Scaled_Shape_Model_granularity(HBitmap *Template_, HBitmap *Mask_, int& NumLevelsOut)
{
	//////zhangyuantest
	__m128i outsidesrli = _mm_srli_epi16(zero, 8);

	pointlefttop_train = cv::Point2f(0, 0);

	if (this->isrunning == 1) {
		return TM_STATUS_IsRunning;
	}
	//防冲突标志位
	this->istraining = 1;



	////zhangyuantest:在这里截取小图
	HBitmap* Template = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat template_cut, mask_cut;
	if (this->flagMask_Assist == 0) {
		Template = Template_;
		Mask = Mask_;
	}
	else {
		int heightcut = this->maskrect_Assist.height;
		int widthcut = this->maskrect_Assist.width;
		template_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		mask_cut = cv::Mat(heightcut, widthcut, CV_8UC1);

		//抠图
		for (int r = 0; r < heightcut; r++) {
			uchar* datatemplate = Template_->Data + int(r + this->maskrect_Assist.y)*Template_->Stride;
			uchar* datatemplatecut = template_cut.ptr<uchar>(r);
			//
			uchar* datamaskassist = this->ImageMaskCut_Assist.ptr<uchar>(r);
			//
			uchar* datamask = Mask_->Data + int(r + this->maskrect_Assist.y)*Mask_->Stride;
			uchar* datamaskcut = mask_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datatemplate + (int)this->offsetMaskCut_x_Assist + c));
				_mm_storeu_si128((__m128i *)(datatemplatecut + c), p1aL_input);
				//
				__m128i p1aL_inputmask = _mm_loadu_si128((__m128i *)(datamask + (int)this->offsetMaskCut_x_Assist + c));
				__m128i p1aL_inputmaskassist = _mm_loadu_si128((__m128i *)(datamaskassist + (int)+c));
				//
				__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_inputmaskassist);
				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
				__m128i p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
				//
				__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_inputmask, p1aL_inputmaskassist), multiparam_lo_128_8);
				__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_inputmask, 8), _mm_srli_epi16(p1aL_inputmaskassist, 8)), multiparam_lo_hi_128_8);
				__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
				//
				_mm_storeu_si128((__m128i *)(datamaskcut + c), p1aL_result);
			}
			for (; c < widthcut; c++) {
				datatemplatecut[c] = datatemplate[c + (int)this->offsetMaskCut_x_Assist];
				//
				if (datamaskassist[c] != 0)    //
				{
					datamaskcut[c] = datamask[c + (int)this->offsetMaskCut_x_Assist];
				}
				else {
					datamaskcut[c] = 0;
				}
			}
		}
		//
		Template->Height = heightcut;
		Template->Width = widthcut;
		Template->Stride = template_cut.step;
		Template->Data = template_cut.data;
		//
		Mask->Height = heightcut;
		Mask->Width = widthcut;
		Mask->Stride = mask_cut.step;
		Mask->Data = mask_cut.data;
	}




	//【0】准备工作1
	int Status = TM_STATUS_OK;
	if (Template->Stride / Template->Width != 1) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->NumLevels_train < 0) || (this->NumLevels_train > 15)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Optimization_train < 0) || (this->Optimization_train > 4)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Metric_train < 0) || (this->Metric_train > 1)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((this->Pregeneration_train < 0) || (this->Pregeneration_train > 1)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	//
	//
	bool HasMask = (Mask != NULL);
	//
	int AutoThreshold = 0;
	if ((this->LowThreshold_train == 0) || (this->HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
	{
		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
		AutoThreshold = 1.0*AutoThreshold;
	}
	if (this->HighThreshold_train == 0)			this->HighThreshold_train = AutoThreshold;
	if (this->LowThreshold_train == 0)			this->LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
	if (this->MinContrast_train == 0)			this->MinContrast_train = this->HighThreshold_train / 2;
	this->MinContrast_train = TM_Max(this->MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
	/////zhangyuantest：取消对特征阈值设置不正确的上下限
	this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 0, 255 * 5.6568);
	this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 0, 255 * 5.6568);
	//
	this->MinContrast_train = TM_ClampI(this->MinContrast_train, 0, 255);
	if (this->LowThreshold_train > this->HighThreshold_train)		this->HighThreshold_train = this->LowThreshold_train;
	if (this->MinContrast_train > this->LowThreshold_train)			this->MinContrast_train = this->LowThreshold_train;			//	最小对比度不能比低阈值还小
	//																														//	如果设置为0，则使用自动层数
	int MaxGranularitySize = max(min(Template->Width, Template->Height) / 8, 1);


	this->ModelID = 0;													//	也要先将其初始化为0值，否则一旦ID分配失败，后续的释放也可能有问题（ID不为0，TM_Clear_Model会执行错误的free指令）
	HBitmap *PyramidT = NULL;										//	必须在前面将其声明而且要初始化为NULL，否则，如果在分配PyramidT之前就执行了FreeMemory，会导致这个变量不存在
	HBitmap *PyramidB = NULL;										//	我们的特征点需要从稍作去噪的图中获取，与其每次都旋转未去噪的图，不如在根源上去噪。
	HBitmap *PyramidM = NULL;										//	蒙版的金字塔信息
	HBitmap TemplateB;												//	保存模板图像的去噪结果
	TemplateB.Data = NULL;
	//
	Shape_Model*SM__ = (Shape_Model *)calloc(1, sizeof(Shape_Model));		//	用calloc分配，清零
	if (SM__ == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		this->Clear_ScaledShape_Model_granularity(SM__);
		this->Clear_Shape_Model();
		//
		this->istraining = 0;
		return Status;
	}
	//	
	SM__->Flag = 20230202;
	SM__->NumLevels = SM__->Reserved = MaxGranularitySize;
	SM__->Width = Template->Width;
	SM__->Height = Template->Height;
	SM__->LowThreshold = this->LowThreshold_train;
	SM__->HighThreshold = this->HighThreshold_train;
	SM__->MinContrast = this->MinContrast_train;
	SM__->Metric = this->Metric_train;
	SM__->MinComponentSize = this->MinComponentSize_train;
	SM__->Pregeneration = this->Pregeneration_train;
	//
	SM__->Node = (Shape_Node *)calloc(MaxGranularitySize, sizeof(Shape_Node));
	SM__->Contours = (Shape_Contours *)calloc(MaxGranularitySize, sizeof(Shape_Contours));
	PyramidT = (HBitmap *)calloc(MaxGranularitySize, sizeof(HBitmap));
	PyramidB = (HBitmap *)calloc(MaxGranularitySize, sizeof(HBitmap));
	PyramidM = (HBitmap *)calloc(MaxGranularitySize, sizeof(HBitmap));
	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
	if (SM__->Node == NULL || SM__->Contours == NULL || PyramidT == NULL || PyramidB == NULL || PyramidM == NULL || TemplateB.Data == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		this->Clear_ScaledShape_Model_granularity(SM__);
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}
	//




	//【2】对模板进行去噪
	memcpy(TemplateB.Data, Template->Data, Template->Height*Template->Stride);
	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_ScaledShape_Model_granularity(SM__);
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}


	//【3】模板图的各层高斯金字塔数据
	Status = TM_CreateGaussGranularity(*Template, PyramidT, MaxGranularitySize);
	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}


	//【4】	模糊后的模板图的各层高斯金字塔数据
	Status = TM_CreateGaussGranularity(TemplateB, PyramidB, MaxGranularitySize);
	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_ScaledShape_Model_granularity(SM__);
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}



	//【5】模糊后的模板图的各层高斯金字塔数据
	if (HasMask == true)
	{
		Status = TM_CreateGaussGranularity(*Mask, PyramidM, MaxGranularitySize);
		//
		if (Status != TM_STATUS_OK) {
			//
			this->Clear_ScaledShape_Model_granularity(SM__);
			this->Clear_Shape_Model();
			//
			if (PyramidT != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
				std::free(PyramidT);
			}
			if (PyramidB != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
				std::free(PyramidB);
			}
			if (PyramidM != NULL)			//	这个无论如何都是要释放的
			{
				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
				std::free(PyramidM);
			}
			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
			//
			this->istraining = 0;
			return Status;
		}
		for (int Y = 0; Y < MaxGranularitySize; Y++)
		{
			Status = TM_Threshold(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride, 127);		//	高斯金字塔是个平滑的过程，必然会产生非黑白的像素，因此这里大于127，就设置为白色了，看是否有必要了
			//
			if (Status != TM_STATUS_OK) {
				//
				this->Clear_ScaledShape_Model_granularity(SM__);
				this->Clear_Shape_Model();
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}


			Status = TM_Dilate_3x3(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride);	//	边缘还要稍微做点扩展
			//
			if (Status != TM_STATUS_OK) {
				this->Clear_ScaledShape_Model_granularity(SM__);
				this->Clear_Shape_Model();
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}
		}
	}
	else
	{
		memset(PyramidM, 0, MaxGranularitySize * sizeof(HBitmap));
	}



	//
    //2024.12.04:zhangyuantest:计算默认的角度自动步长和缩放自动步长
	this->AngleStep_auto = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
	//
	Status = TM_GetAutoScaleStep(PyramidT[0], PyramidB[0], PyramidM[0], this->ScaleStep_auto, this->ScaleCStep_auto);
	this->ScaleStep_auto = TM_Min(this->ScaleStep_auto, this->ScaleCStep_auto);
	//




	//【6】计算各个颗粒度下的基础模板
	vector<int> FeatureSizeGranularity;
	for (int Y = 0; Y < MaxGranularitySize; Y++)
	{
		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)Y)), 5);
		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)Y)), 5);
		SM__->Node[Y].Width = PyramidT[Y].Width;
		SM__->Node[Y].Height = PyramidT[Y].Height;
		SM__->Node[Y].Reserved = -1;

		//	使用共同的创建轮廓的函数,注意每一层的最小组件数量也要相应的减少  //_none
		Status = IM_Create_Shape_Model_Contours_none(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, this->Optimization_train, this->MinComponentSize_train >> Y, SM__->Contours[Y]);
		if (Status != TM_STATUS_OK) {
			FeatureSizeGranularity.push_back(0);
		}
		else {
			FeatureSizeGranularity.push_back(SM__->Contours[Y].PointAmount);
		}
	}



	//【7】选择合适的粗糙颗粒度、精细颗粒度
	int GranularitySizeHough = 1;
	int GranularitySizeFine = 1;
	int GranularitySizeFinal = 1;
	//
	GranularitySize.clear();
	//
	for (int i = FeatureSizeGranularity.size() - 1; i >= 0; i--) {
		if (GranularitySizeHough == 1 && (FeatureSizeGranularity[i] > 1000 || FeatureSizeGranularity[i] > FeatureSizeGranularity[0] * 0.25)) {
			GranularitySizeHough = i + 1;
		}
		if (GranularitySizeFine == 1 && (FeatureSizeGranularity[i] > 3000 || FeatureSizeGranularity[i] > FeatureSizeGranularity[0] * 0.5)) {
			GranularitySizeFine = i + 1;
		}
	}
	//
	GranularitySize = { GranularitySizeFinal,GranularitySizeFine, GranularitySizeHough };





	//【6】为基础模版增加一些和尺度相关的信息
	Shape_Model*SM = (Shape_Model *)calloc(1, sizeof(Shape_Model));		//	用calloc分配，清零
	if (SM == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		this->Clear_Shape_Model();
		//
		this->istraining = 0;
		return Status;
	}
	//
	this->ModelID = (IntPtr)(SM);
	SM->Flag = 20230202;
	SM->NumLevels = SM->Reserved = 3;
	SM->AutoLevels = 3;
	SM->Width = Template->Width;
	SM->Height = Template->Height;
	SM->LowThreshold = this->LowThreshold_train;
	SM->HighThreshold = this->HighThreshold_train;
	SM->MinContrast = this->MinContrast_train;
	SM->Metric = this->Metric_train;
	SM->MinComponentSize = this->MinComponentSize_train;
	SM->Pregeneration = this->Pregeneration_train;
	//
	SM->Node = (Shape_Node *)calloc(SM->NumLevels, sizeof(Shape_Node));
	SM->Contours = (Shape_Contours *)calloc(SM->NumLevels, sizeof(Shape_Contours));
	//
	this->AngleSteps_auto.clear();
	this->ScaleSteps_auto.clear();
	this->ScaleCSteps_auto.clear();
	this->Contrasts_auto.clear();
	for (int Y1 = 0; Y1 < 3; Y1++)
	{
		int Y = GranularitySize[Y1] - 1;   //当前层颗粒度-1


		////zhangyuantest:记录每层金字塔的步长
		this->AngleSteps_auto.push_back(TM_GetAutoAngleStep(PyramidT[Y]) * 180 / TM_PI);   //*0.5
		float ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel;
		Status = TM_GetAutoScaleStep(PyramidT[Y], PyramidB[Y], PyramidM[Y], ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel);
		this->ScaleSteps_auto.push_back(TM_Min(ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel));  //*0.5
		this->ScaleCSteps_auto.push_back(TM_Min(ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel));
		//


		//
		int LevelsNum = lowerPowerOfTwo(Y + 1);
		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)LevelsNum)), 5);
		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)LevelsNum)), 5);
		this->Contrasts_auto.push_back(NewLowContrast);




		SM->Node[Y1].Width = PyramidT[Y].Width;
		SM->Node[Y1].Height = PyramidT[Y].Height;
		SM->Node[Y1].Reserved = -1;
		//	使用共同的创建轮廓的函数,注意每一层的最小组件数量也要相应的减少   //_none
		Status = IM_Create_Shape_Model_Contours_reference(PyramidT[Y], PyramidB[Y], PyramidM[Y],NewLowContrast, NewHighContrast, this->Optimization_train, this->MinComponentSize_train >> Y, SM->Contours[Y1]);

	}



	//FreeMemory:
	if (Status != TM_STATUS_OK) {
		this->Clear_ScaledShape_Model_granularity(SM__);
		this->Clear_Shape_Model();
	}
	if (PyramidT != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidT, MaxGranularitySize, false);
		std::free(PyramidT);
	}
	if (PyramidB != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidB, MaxGranularitySize, false);
		std::free(PyramidB);
	}
	if (PyramidM != NULL)			//	这个无论如何都是要释放的
	{
		if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, MaxGranularitySize, false);
		std::free(PyramidM);
	}
	if (TemplateB.Data != NULL)	std::free(TemplateB.Data);




	//
	this->Clear_ScaledShape_Model_granularity(SM__);
	this->istraining = 0;
	return Status;
}



#define  CV_CMP(a,b)    (((a) > (b)) - ((a) < (b)))
#define  CV_SIGN(a)     CV_CMP((a),0)
vector<int> sort_indexes_as_sortyet(vector<vector<int>>& v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1][0] < v[i2][0]; });//这样是降序，改成<就是升序了
	return idx;
}


bool PMAlignTool::GetConnections_FromBinaryImage(cv::Mat& ImageInput, vector<Region>& connections, int offsetx, int offsety, int MaxResultNums) {

	
	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(ImageInput.rows);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
	//
	int ImageInputRows = ImageInput.rows;
	int ImageInputCols = ImageInput.cols;
	int ImageInputRows_1 = ImageInput.rows - 1;
	int ImageInputCols_1 = ImageInput.cols - 1;
	//中间变量
	vector<int> labelsintersection;
	int runstarttemp_1 = 0;   //runstarttemp-1
	int runendtemp_1 = 0;   //runendtemp+1
	vector<Run> thisrow_indexruns;
	vector<Run> lastrow_indexruns;
	//
	vector<int>::iterator it_temp;
	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
	int i;
	//
	//【处理第一行图像】
	uchar graynow;
	bool flag = 0;
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	bool graynowflag;
	int lastrow_indexruns_size;
	const uchar* r_data = nullptr;
	const Run* elementrun = nullptr;
	//
	for (r = 0; r < ImageInputRows; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		flag = 0;
		r_data = ImageInput.ptr<uchar>(r);
		//
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引


		//【处理除了最后一列外的所有列】
		for (c = 0; c < ImageInputCols; c++) {
			graynow = r_data[c];
			graynowflag = (graynow != 0);
			if (flag == 0) {
				if (graynowflag == 0) {
					//[1]
					continue;
				}
				else {
					//[2]
					runstarttemp = c;
					flag = 1;
					//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
					if (c == ImageInputCols_1) {
						//【计算当前run的label】
						runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
						runendtemp_1 = c + 1;   //runendtemp+1
						//如果不是第一行，判断和上一行哪些run相邻
						//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
						labelsintersection.clear();
						////【实现1】
						valuetemp = 0;
						for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
							elementrun = &lastrow_indexruns[i];
							if (elementrun->end < runstarttemp_1) {
								continue;
							}
							else if (c < elementrun->start) {     //runendtemp_1
								break;
							}
							else {
								labelsintersection.push_back(elementrun->label);
								if (valuetemp == 0) {
									last_start_intersection = i;
									runlabeltemp = elementrun->label;
									valuetemp++;
								}
							}
						}


						//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
						if (valuetemp == 0) {
							runlabeltemp = label;
							label++;
						}
						else {
							std::sort(labelsintersection.begin(), labelsintersection.end());
							labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
							if (labelsintersection.size() > 1) {
								label_equals.push_back(labelsintersection);
							}
						}

						//
						thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
						flag = 0;
						continue;
					}
					continue;
				}
			}
			else {
				//[4]如果当前为0，结束一个run并保存
				if (graynowflag == 0) {                   //flag == 1 && 

					runstarttemp_1 = runstarttemp - 1;
					//如果不是第一行，判断和上一行哪些run相邻
					//1.遍历上一行的所有run，找出与当前run有重叠的所有run的编号
					labelsintersection.clear();
					////【实现1】
					valuetemp = 0;
					for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
						elementrun = &lastrow_indexruns[i];
						if (elementrun->end < runstarttemp_1) {
							continue;
						}
						else if (c < elementrun->start) {     //runendtemp_1
							break;
						}
						else {
							labelsintersection.push_back(elementrun->label);
							if (valuetemp == 0) {
								last_start_intersection = i;
								runlabeltemp = elementrun->label;
								valuetemp++;
							}
						}
					}


					//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
					if (valuetemp == 0) {
						runlabeltemp = label;
						label++;
					}
					else {
						std::sort(labelsintersection.begin(), labelsintersection.end());
						labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
						if (labelsintersection.size() > 1) {
							label_equals.push_back(labelsintersection);
						}
					}


					//3.
					thisrow_indexruns.push_back(Run(runstarttemp, c - 1, r, runlabeltemp));
					flag = 0;
					continue;
				}



				//[3]如果flag为1并且图像最后一列为1要结束当前run，并保存这个run
				if (c == ImageInputCols_1) {
					//【计算当前run的label】
					runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
					runendtemp_1 = c + 1;   //runendtemp+1
					//如果不是第一行，判断和上一行哪些run相邻
					//[1]遍历上一行的所有run，找出与当前run有重叠的所有run的编号
					labelsintersection.clear();
					////【实现1】
					valuetemp = 0;
					for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
						elementrun = &lastrow_indexruns[i];
						if (elementrun->end < runstarttemp_1) {
							continue;
						}
						else if (c < elementrun->start) {     //runendtemp_1
							break;
						}
						else {
							labelsintersection.push_back(elementrun->label);
							if (valuetemp == 0) {
								last_start_intersection = i;
								runlabeltemp = elementrun->label;
								valuetemp++;
							}
						}
					}


					//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
					if (valuetemp == 0) {
						runlabeltemp = label;
						label++;
					}
					else {
						std::sort(labelsintersection.begin(), labelsintersection.end());
						labelsintersection.erase(std::unique(labelsintersection.begin(), labelsintersection.end()), labelsintersection.end());
						if (labelsintersection.size() > 1) {
							label_equals.push_back(labelsintersection);
						}
					}

					///
					thisrow_indexruns.push_back(Run(runstarttemp, c, r, runlabeltemp));
					flag = 0;
					continue;
				}
			}
		}
		runs[r] = (thisrow_indexruns);
	}

	//insInfo("timeINS_1:获取游程, %.3f ms", insTime2(&tm0));



	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as_sortyet(label_equals);
	//
	int index_temp = 0;
	for (int& element : sort_minindex_vector) {
		for (int& element1 : label_equals[element]) {
			labelsbelongs[element1].push_back(index_temp);
		}
		index_temp++;
	}
	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));



	//【2】
	//labeltoconnection为本步要输出的label的查找表
	vector<int> map_LabelsInResults(label, -1);
	int count = 0;
	vector<int> Add_labelsbelongs;
	vector<int> Do_labelsbelongs;
	//
	int labelsbelongssize = labelsbelongs.size();
	for (int i = 0; i < labelsbelongssize; i++) {
		if (labeltoconnection[i] != i) {
			continue;
		}
		map_LabelsInResults[i] = count;
		count++;
		//
		Do_labelsbelongs = { i };
		while (1) {
			Add_labelsbelongs.clear();
			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
					for (int& p : label_equals[sort_minindex_vector[k]]) {
						if (labeltoconnection[p] != i) {
							labeltoconnection[p] = i;
							Add_labelsbelongs.push_back(p);
						}

					}
				}
			}
			if (Add_labelsbelongs.size() == 0) {
				break;
			}
			else {
				Do_labelsbelongs = Add_labelsbelongs;
			}
		}
	}


	//insInfo("timeINS_2:梳理等价对, %.3f ms", insTime2(&tm0));



	//【3.获取每个连通域包含的游程】
	{
		connections.clear();
		connections.resize(count);
		Region* element = nullptr;
		r = 0;
		for (const vector<Run>& elementRuns : runs) {
			for (const Run& elementRun : elementRuns) {
				element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
				if (r + offsety > element->rowend) {
					element->rowend = r + offsety;
					element->col_informations.insert(element->col_informations.end(), { elementRun.start + offsetx ,elementRun.end + offsetx });
					if (element->rowstart == -1) {
						element->rowstart = r + offsety;
					}
					element->area += (elementRun.end - elementRun.start + 1);
					//
					//element->Runs.push_back({ elementRun });
				}
				else {
					element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start + offsetx, elementRun.end + offsetx });

					//element->col_informations.back().push_back(elementRun.start);
					//element->col_informations.back().push_back(elementRun.end);
					element->area += (elementRun.end - elementRun.start + 1);
					//
					//element->Runs.back().push_back(elementRun);
				}
			}
			r++;
		}
	}
	//insInfo("timeINS_3:数据打包, %.3f ms", insTime2(&tm0));

	return true;
}




void PMAlignTool::DrawConnection(cv::Mat& ImageDisp, Region& connection, int grayval) {
	if (ImageDisp.channels() == 3) {
		return;
	}
	//ImageDisp.setTo(0);
	//
	int width = ImageDisp.cols;
	int height = ImageDisp.rows;
	//绘制结果
	for (int j = 0; j < connection.col_informations.size(); j++) {
		for (int k = 0; k < connection.col_informations[j].size(); k += 2) {
			for (int p = connection.col_informations[j][k]; p <= connection.col_informations[j][k + 1]; p++) {
				ImageDisp.at <uchar>(connection.rowstart + j, p) = grayval;
			}
		}
	}
	return;
}



//测试版本：金字塔版本伪装的颗粒度版本，颗粒度只可以选2、4、8、16的测试版本

//int PMAlignTool::Create_Scaled_Shape_Model(HBitmap *Template_, HBitmap *Mask_, int& NumLevelsOut)
//{
//	//////zhangyuantest
//	start = static_cast<double>(cv::getTickCount());
//	__m128i outsidesrli = _mm_srli_epi16(zero, 8);
//
//
//
//	if (this->isrunning == 1) {
//		return TM_STATUS_IsRunning;
//	}
//	//防冲突标志位
//	this->istraining = 1;
//
//
//
//	////测试代码
//	//cv::Mat tt(Template->Height, Template->Width,CV_8UC1, Template->Data, Template->Stride);
//	//cv::Mat mm(Mask->Height, Mask->Width, CV_8UC1, Mask->Data, Mask->Stride);
//
//
//	////zhangyuantest:在这里截取小图
//	HBitmap* Template = new HBitmap();
//	HBitmap* Mask = new HBitmap();
//	cv::Mat template_cut, mask_cut;
//	if (this->flagMask_Assist == 0) {
//		Template = Template_;
//		Mask = Mask_;
//	}
//	else {
//		int heightcut = this->maskrect_Assist.height;
//		int widthcut = this->maskrect_Assist.width;
//		template_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//		mask_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//
//		//抠图
//		for (int r = 0; r < heightcut; r++) {
//			uchar* datatemplate = Template_->Data + int(r + this->maskrect_Assist.y)*Template_->Stride;
//			uchar* datatemplatecut = template_cut.ptr<uchar>(r);
//			//
//			uchar* datamaskassist = this->ImageMaskCut_Assist.ptr<uchar>(r);
//			//
//			uchar* datamask = Mask_->Data + int(r + this->maskrect_Assist.y)*Mask_->Stride;
//			uchar* datamaskcut = mask_cut.ptr<uchar>(r);
//			//
//			int c = 0;
//			for (; c < widthcut - 15; c += 16)
//			{
//				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datatemplate + (int)this->offsetMaskCut_x_Assist + c));
//				_mm_storeu_si128((__m128i *)(datatemplatecut + c), p1aL_input);
//				//
//				__m128i p1aL_inputmask = _mm_loadu_si128((__m128i *)(datamask + (int)this->offsetMaskCut_x_Assist + c));
//				__m128i p1aL_inputmaskassist = _mm_loadu_si128((__m128i *)(datamaskassist + (int)+c));
//				//
//				__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_inputmaskassist);
//				__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, outside), multiparam_lo_128_8);
//				__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
//				__m128i p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
//				//
//				__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_inputmask, p1aL_inputmaskassist), multiparam_lo_128_8);
//				__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_inputmask, 8), _mm_srli_epi16(p1aL_inputmaskassist, 8)), multiparam_lo_hi_128_8);
//				__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
//				//
//				_mm_storeu_si128((__m128i *)(datamaskcut + c), p1aL_result);
//			}
//			for (; c < widthcut; c++) {
//				datatemplatecut[c] = datatemplate[c + (int)this->offsetMaskCut_x_Assist];
//				//
//				if (datamaskassist[c] != 0)    //
//				{
//					datamaskcut[c] = datamask[c + (int)this->offsetMaskCut_x_Assist];
//				}
//				else {
//					datamaskcut[c] = 0;
//				}
//			}
//		}
//		//
//		Template->Height = heightcut;
//		Template->Width = widthcut;
//		Template->Stride = template_cut.step;
//		Template->Data = template_cut.data;
//		//
//		Mask->Height = heightcut;
//		Mask->Width = widthcut;
//		Mask->Stride = mask_cut.step;
//		Mask->Data = mask_cut.data;
//	}
//
//
//
//
//	//【0】准备工作1
//	int Status = TM_STATUS_OK;
//	if (Template->Stride / Template->Width != 1) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->NumLevels_train < 0) || (this->NumLevels_train > 15)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->Optimization_train < 0) || (this->Optimization_train > 4)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->Metric_train < 0) || (this->Metric_train > 1)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((this->Pregeneration_train < 0) || (this->Pregeneration_train > 1)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	//
//	//
//	bool HasMask = (Mask != NULL);
//	//
//	int AutoThreshold = 0;
//	if ((this->LowThreshold_train == 0) || (this->HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
//	{
//		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
//		AutoThreshold = 1.0*AutoThreshold;
//	}
//	if (this->HighThreshold_train == 0)			this->HighThreshold_train = AutoThreshold;
//	if (this->LowThreshold_train == 0)			this->LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
//	if (this->MinContrast_train == 0)			this->MinContrast_train = this->HighThreshold_train / 2;
//	this->MinContrast_train = TM_Max(this->MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
//	/////zhangyuantest：取消对特征阈值设置不正确的上下限
//	this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 0, 255 * 5.6568);
//	this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 0, 255 * 5.6568);
//
//
//	this->MinContrast_train = TM_ClampI(this->MinContrast_train, 0, 255);
//	if (this->LowThreshold_train > this->HighThreshold_train)		this->HighThreshold_train = this->LowThreshold_train;
//	if (this->MinContrast_train > this->LowThreshold_train)			this->MinContrast_train = this->LowThreshold_train;			//	最小对比度不能比低阈值还小
//
//	int AutoLevel = max(TM_GetAutoPyramidLevelS(*Template), this->NumLevels_train);            //逻辑：短边到8
//
//
//	this->ModelID = 0;													//	也要先将其初始化为0值，否则一旦ID分配失败，后续的释放也可能有问题（ID不为0，TM_Clear_Model会执行错误的free指令）
//	HBitmap *PyramidT = NULL;										//	必须在前面将其声明而且要初始化为NULL，否则，如果在分配PyramidT之前就执行了FreeMemory，会导致这个变量不存在
//	HBitmap *PyramidB = NULL;										//	我们的特征点需要从稍作去噪的图中获取，与其每次都旋转未去噪的图，不如在根源上去噪。
//	HBitmap *PyramidM = NULL;										//	蒙版的金字塔信息
//	HBitmap TemplateB;												//	保存模板图像的去噪结果
//	TemplateB.Data = NULL;
//	//
//	Shape_Model*SM = (Shape_Model *)calloc(1, sizeof(Shape_Model));		//	用calloc分配，清零
//	if (SM == NULL) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		this->Clear_Shape_Model();
//		//
//		this->istraining = 0;
//		return Status;
//	}
//	this->ModelID = (IntPtr)(SM);
//	//
//	SM->Flag = 20230202;
//	SM->NumLevels = SM->Reserved = AutoLevel;
//	SM->AutoLevels = AutoLevel;
//	SM->Width = Template->Width;
//	SM->Height = Template->Height;
//	SM->LowThreshold = this->LowThreshold_train;
//	SM->HighThreshold = this->HighThreshold_train;
//	SM->MinContrast = this->MinContrast_train;
//	SM->Metric = this->Metric_train;
//	SM->MinComponentSize = this->MinComponentSize_train;
//	SM->Pregeneration = this->Pregeneration_train;
//	//
//	SM->Node = (Shape_Node *)calloc(SM->NumLevels, sizeof(Shape_Node));
//	SM->Contours = (Shape_Contours *)calloc(SM->NumLevels, sizeof(Shape_Contours));
//	PyramidT = (HBitmap *)calloc(AutoLevel, sizeof(HBitmap));
//	PyramidB = (HBitmap *)calloc(AutoLevel, sizeof(HBitmap));
//	PyramidM = (HBitmap *)calloc(AutoLevel, sizeof(HBitmap));
//	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
//	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
//	if (SM->Node == NULL || SM->Contours == NULL || PyramidT == NULL || PyramidB == NULL || PyramidM == NULL || TemplateB.Data == NULL) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//			std::free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//	//
//
//
//
//
//	//【2】对模板进行去噪
//	//Status = TM_GaussBlur(Template->Data, TemplateB.Data, Template->Width, Template->Height, Template->Stride, 1.0);   //1.0f
//	memcpy(TemplateB.Data, Template->Data, Template->Height*Template->Stride);
//
//
//	////zhangyuantest显示当前canny结果图
//	//cv::Mat Gausszy(Template->Height, Template->Width, CV_8UC1, TemplateB.Data, Template->Stride);
//
//
//
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//			std::free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//
//	//【3】模板图的各层高斯金字塔数据
//	Status = TM_CreateGaussPyramid(*Template, PyramidT, AutoLevel, false);
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//			std::free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//
//	//【4】	模糊后的模板图的各层高斯金字塔数据
//	Status = TM_CreateGaussPyramid(TemplateB, PyramidB, AutoLevel, false);
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//			std::free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//
//
//	//【5】模糊后的模板图的各层高斯金字塔数据
//	if (HasMask == true)
//	{
//		Status = TM_CreateGaussPyramid(*Mask, PyramidM, AutoLevel, false);
//		//
//		if (Status != TM_STATUS_OK) {
//			//
//			this->Clear_Shape_Model();
//			//
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//				std::free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//				std::free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//				std::free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//		for (int Y = 0; Y < AutoLevel; Y++)
//		{
//			Status = TM_Threshold(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride, 127);		//	高斯金字塔是个平滑的过程，必然会产生非黑白的像素，因此这里大于127，就设置为白色了，看是否有必要了
//			//
//			if (Status != TM_STATUS_OK) {
//				//
//				this->Clear_Shape_Model();
//				//
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//					std::free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//
//
//			Status = TM_Dilate_3x3(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride);	//	边缘还要稍微做点扩展
//			//
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//				//
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//					std::free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)std::free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//	}
//	else
//	{
//		memset(PyramidM, 0, AutoLevel * sizeof(HBitmap));
//	}
//
//
//
//
//	//【6】为基础模版增加一些和尺度相关的信息
//
//	//2024.12.04:zhangyuantest
//	this->AngleStep_auto = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
//	Status = TM_GetAutoScaleStep(PyramidT[0], PyramidB[0], PyramidM[0], this->ScaleStep_auto, this->ScaleCStep_auto);
//	this->ScaleStep_auto = TM_Min(this->ScaleStep_auto, this->ScaleCStep_auto);
//	if (Status != TM_STATUS_OK) {
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//			std::free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//	//
//	SM->ScaleRMin = 1.0;
//	SM->ScaleRMax = 1.0;
//
//	//
//	this->AngleSteps_auto.clear();
//	this->ScaleSteps_auto.clear();
//	this->ScaleCSteps_auto.clear();
//	this->Contrasts_auto.clear();
//	//
//	vector<int> FeatureNums_Level;
//	//
//	for (int Y = 0; Y < AutoLevel; Y++)
//	{
//		////zhangyuantest:记录每层金字塔的步长
//		this->AngleSteps_auto.push_back(TM_GetAutoAngleStep(PyramidT[Y]) * 180 / TM_PI);   //*0.5
//		//
//		float ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel;
//		Status = TM_GetAutoScaleStep(PyramidT[Y], PyramidB[Y], PyramidM[Y], ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel);
//		this->ScaleSteps_auto.push_back(TM_Min(ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel));  //*0.5
//		this->ScaleCSteps_auto.push_back(TM_Min(ScaleStep_auto_thislevel, ScaleCStep_auto_thislevel));
//		//
//
//
//		////	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
//		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)Y)), 5);
//		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)Y)), 5);
//		this->Contrasts_auto.push_back(NewLowContrast);
//		//
//		SM->Node[Y].Width = PyramidT[Y].Width;
//		SM->Node[Y].Height = PyramidT[Y].Height;
//		SM->Node[Y].Reserved = -1;
//
//		//	使用共同的创建轮廓的函数,注意每一层的最小组件数量也要相应的减少
//		//
//		if (Y!=0) {
//			Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, TM_Optimization_Point_Reduction_None    //TM_Optimization_Point_Reduction_None
//				//this->Optimization_train
//				, 2 >> Y, SM->Contours[Y]);
//		}
//		else
//		{
//			//Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, this->Optimization_train
//			//	, 2, SM->Contours[Y]);
//
//			Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, TM_Optimization_Point_Reduction_None    //TM_Optimization_Point_Reduction_None
//				, 2 >> Y, SM->Contours[Y]);
//		}
//
//
//		//	如果返回的错误是没有足够的特征点或者是F53特征点已经少于20个像素了，并且不是第一层金字塔，那么我们就修改自动色阶的值
//		//	为上一层的值，而为了避免重新分配已经好的内存，我们不去重新分配了（重新分配内存如果失败，不好去弄内存释放的工作的)
//		//	而是直接用Reserved变量保存前面计算的NumLevels，这样在释放内存的时候用这个Reserved变量，就可以了，这是个临时的解决方案
//		//	如果是第一层金字塔，则返货错误值
//		if ((Status == TM_STATUS_SM_NOTENOUGHFEATURES) || (SM->Contours[Y].PointAmount < 20))
//		{
//			if (Y != 0)
//			{
//				SM->Reserved = AutoLevel;		//	保存旧的值
//				SM->NumLevels = AutoLevel = Y;	//	设置为上一层的的值
//				Status = TM_STATUS_OK;			//	恢复当前的程序状态
//				break;							//	可以退出了，没必要在继续往下计算
//			}
//			else
//			{
//				SM->Reserved = AutoLevel;		//	保存旧的值
//				SM->NumLevels = AutoLevel = 0;	//	
//				Status = TM_STATUS_SM_NOTENOUGHFEATURES;			//	设定返回的错误码
//				//
//				{
//					this->Clear_Shape_Model();
//					if (PyramidT != NULL)			//	这个无论如何都是要释放的
//					{
//						TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//						std::free(PyramidT);
//					}
//					if (PyramidB != NULL)			//	这个无论如何都是要释放的
//					{
//						TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//						std::free(PyramidB);
//					}
//					if (PyramidM != NULL)			//	这个无论如何都是要释放的
//					{
//						if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//						std::free(PyramidM);
//					}
//					if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//					//
//					this->istraining = 0;
//					return Status;
//				}
//			}
//		}
//		if (Status != TM_STATUS_OK) {
//			//
//			this->Clear_Shape_Model();
//			//
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//				std::free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//				std::free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//				std::free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//		//
//		FeatureNums_Level.push_back(SM->Contours[Y].PointAmount);
//	}
//
//
//
//	//计算this->PyramidLevelLow和this->PyramidLevelHigh
//	this->PyramidLevelLow = 0;
//	this->PyramidLevelHigh = 0;
//	for (int Y = FeatureNums_Level.size()-1; Y >=0; Y--) {
//		if (FeatureNums_Level[Y]>500 && this->PyramidLevelLow==0) {
//			this->PyramidLevelLow = Y;
//		}
//		if (FeatureNums_Level[Y] >2000 && this->PyramidLevelHigh==0) {
//			this->PyramidLevelHigh = Y;
//		}
//	}
//
//
//	this->PyramidLevelHigh = min(this->PyramidLevelHigh,3);
//
//
//
//
//	//计算用于显示的特征this->MinComponentSize_train
//	{
//		Status = IM_Create_Shape_Model_Contours(PyramidT[this->PyramidLevelHigh], PyramidB[this->PyramidLevelHigh], PyramidM[this->PyramidLevelHigh], this->Contrasts_auto[this->PyramidLevelHigh], this->Contrasts_auto[this->PyramidLevelHigh]*2, TM_Optimization_Point_Reduction_None, 1 >> this->PyramidLevelHigh, SM->ContoursSubPixel);
//		for (int i = 0; i < SM->ContoursSubPixel.PointAmount; i++) {
//			for (int j = 0; j < this->PyramidLevelHigh; j++) {
//				SM->ContoursSubPixel.PosX[i] = (SM->ContoursSubPixel.PosX[i] * 2) + 0.5;  // 映射回上一层
//				SM->ContoursSubPixel.PosY[i] = (SM->ContoursSubPixel.PosY[i] * 2) + 0.5;
//			}
//			//
//			SM->ContoursSubPixel.PosX[i] += 0.5;
//			SM->ContoursSubPixel.PosY[i] += 0.5;
//		}
//		SM->ContoursSubPixel.Width = SM->Contours[0].Width;
//		SM->ContoursSubPixel.Height = SM->Contours[0].Height;
//		SM->ContoursSubPixel.Rect = SM->Contours[0].Rect;
//		//
//		FeatureLength = pow(2, this->PyramidLevelHigh);
//
//
//	}
//
//
//	//2025.01.10zhangyuantest
//	if (this->PyramidLevelHigh != 0) {
//		Shape_Contours ContoursLevel0;
//		//
//		//根据this->PyramidLevelHigh来调整最底层特征
//		int Width = PyramidT[0].Width, Height = PyramidT[0].Height, Stride = PyramidT[0].Stride;
//		//
//		cv::Mat FeaturesLevelHigh(Height, Width, CV_32FC1, cv::Scalar(0));
//		for (int i = 0; i < SM->ContoursSubPixel.PointAmount; i++) {
//			int y = min(max(int(round(SM->ContoursSubPixel.PosY[i])), 0), Height - 1);
//			int x = min(max(int(round(SM->ContoursSubPixel.PosX[i])), 0), Width - 1);
//			FeaturesLevelHigh.at<float>(y, x) = SM->ContoursSubPixel.Angle[i];
//		}
//		//
//		cv::Mat FeaturesLevel0(Height, Width, CV_32FC3, cv::Scalar(0,0,0));
//	
//		for (int i = 0; i < SM->Contours[0].PointAmount; i++) {
//			int y = min(max(int(round(SM->Contours[0].PosY[i])), 0), Height - 1);
//			int x = min(max(int(round(SM->Contours[0].PosX[i])), 0), Width - 1);
//			FeaturesLevel0.at<cv::Vec3f>(y, x) = { SM->Contours[0].Angle[i] , SM->Contours[0].PosX[i],SM->Contours[0].PosY[i] };
//	    }
//		//
//		ContoursLevel0.PointAmount = SM->ContoursSubPixel.PointAmount;
//		ContoursLevel0.PosX = (float *)malloc(ContoursLevel0.PointAmount * sizeof(float));
//		ContoursLevel0.PosY = (float *)malloc(ContoursLevel0.PointAmount * sizeof(float));
//		ContoursLevel0.Angle = (float *)malloc(ContoursLevel0.PointAmount * sizeof(float));
//		//
//		int PointAmount = 0;
//		
//		for (int i = 0; i < SM->ContoursSubPixel.PointAmount; i++) {
//			//在FeatureLength*FeatureLength范围内找到与当前角度最接近的点
//			int pointx = SM->ContoursSubPixel.PosX[i]/ FeatureLength;
//			int pointy = SM->ContoursSubPixel.PosY[i]/ FeatureLength;
//			float pointangle = SM->ContoursSubPixel.Angle[i];
//			//
//			float  minsub = 10;
//			float posx = pointx * FeatureLength, posy = pointy * FeatureLength, angle = pointangle;
//			//
//			int flag = 0;
//			//
//			for (int r = max(pointy*FeatureLength, 0); r < min(pointy*FeatureLength + FeatureLength, Height); r++) {
//				for (int c = max(pointx*FeatureLength, 0); c < min(pointx*FeatureLength + FeatureLength, Width); c++) {
//					cv::Vec3f infosnow = FeaturesLevel0.at<cv::Vec3f>(r, c);
//					//
//					if (abs(infosnow[0]) > 0 && abs(infosnow[0] - pointangle) < minsub) {
//						minsub = abs(infosnow[0] - pointangle);
//						posx = infosnow[1];
//						posy = infosnow[2];
//						angle = infosnow[0];
//						flag = 1;
//					}
//				}
//			}
//			//
//			if (flag) {
//				ContoursLevel0.PosX[PointAmount] = posx;
//				ContoursLevel0.PosY[PointAmount] = posy;
//				ContoursLevel0.Angle[PointAmount++] = angle;
//			}
//		}
//		ContoursLevel0.PointAmount = PointAmount;
//		//
//		SM->Contours[0].PointAmount = PointAmount;
//		(float *)memcpy(SM->Contours[0].PosX, ContoursLevel0.PosX, PointAmount * sizeof(float));
//		(float *)memcpy(SM->Contours[0].PosY, ContoursLevel0.PosY, PointAmount * sizeof(float));
//		(float *)memcpy(SM->Contours[0].Angle, ContoursLevel0.Angle, PointAmount * sizeof(float));
//		////
//		//SM->ContoursSubPixel.PointAmount = PointAmount;
//		//(float *)memcpy(SM->ContoursSubPixel.PosX, ContoursLevel0.PosX, SM->ContoursSubPixel.PointAmount * sizeof(float));
//		//(float *)memcpy(SM->ContoursSubPixel.PosY, ContoursLevel0.PosY, SM->ContoursSubPixel.PointAmount * sizeof(float));
//		//(float *)memcpy(SM->ContoursSubPixel.Angle, ContoursLevel0.Angle, SM->ContoursSubPixel.PointAmount * sizeof(float));
//	
//		//释放内存
//		if (ContoursLevel0.PosX != NULL)	std::free(ContoursLevel0.PosX);
//		if (ContoursLevel0.PosY != NULL)	std::free(ContoursLevel0.PosY);
//		if (ContoursLevel0.Angle != NULL)	std::free(ContoursLevel0.Angle);
//	}
//
//
//
//
//	//zytest
//	//根据各个金字塔层数的特征点个数，判断选择哪个金字塔层作为最高金字塔层数（并把多余的金字塔层信息释放掉）
//	NumLevelsOut = AutoLevel;
//	for (int Y = 0; Y < AutoLevel; Y++) {
//		if (SM->Contours[Y].PointAmount < 20) {
//			NumLevelsOut = max(Y - 1, 1);
//			break;
//		}
//	}
//
//	SM->Reserved = NumLevelsOut;
//	this->NumLevels_train = NumLevelsOut;
//	//释放多余层数据
//	if (NumLevelsOut < AutoLevel) {
//		Shape_Model *NM = (Shape_Model *)this->ModelID;
//		//	节点数据
//		//	轮廓数据
//		if (NM->Contours != NULL)
//		{
//			for (int Y = NumLevelsOut; Y < AutoLevel; Y++)
//			{
//				if (NM->Contours[Y].PosX != NULL)	std::free(NM->Contours[Y].PosX);
//				if (NM->Contours[Y].PosY != NULL)	std::free(NM->Contours[Y].PosY);
//				if (NM->Contours[Y].Angle != NULL)	std::free(NM->Contours[Y].Angle);
//			}
//		}
//	}
//
//
//
//
//	//FreeMemory:
//	if (Status != TM_STATUS_OK) {
//		this->Clear_Shape_Model();
//	}
//	if (PyramidT != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidT, AutoLevel, false);
//		std::free(PyramidT);
//	}
//	if (PyramidB != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidB, AutoLevel, false);
//		std::free(PyramidB);
//	}
//	if (PyramidM != NULL)			//	这个无论如何都是要释放的
//	{
//		if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, AutoLevel, false);
//		std::free(PyramidM);
//	}
//	if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//
//
//
//
//	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
//	start = static_cast<double>(cv::getTickCount());
//	//
//	this->istraining = 0;
//	return Status;
//}






int PMAlignTool::TM_Edge_Sobel_Src_train(HBitmap Src, float *Gradient)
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
		float *LineP = Gradient + Y * Width;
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
		//
		for (int X = 0; X < Width; X++)
		{
			int DeriX = First[X] - First[X + 2] + (Second[X] - Second[X + 2]) * 2 + Third[X] - Third[X + 2];
			int DeriY = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			float Mag = sqrtf(DeriX * DeriX + DeriY * DeriY + 0.0f);
			LineP[X] = Mag;
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;
}



