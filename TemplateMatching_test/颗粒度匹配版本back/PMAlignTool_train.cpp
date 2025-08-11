#include"pch.h"
#include"PMAlignTool.h"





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
//
//
//	////zhangyuantest:在这里截取小图
//	//记录原始roi相对于扩展后roi的相对框（用于同步做金字塔）
//	this->roi_comparetodilate = cv::Rect(0, 0, Template_->Width, Template_->Height);
//	//
//	HBitmap* Template = new HBitmap();
//	HBitmap* Mask = new HBitmap();
//	cv::Mat template_cut, mask_cut;
//	if (this->flagMask_Assist == 0) {
//		Template = Template_;
//		Mask = Mask_;
//	}
//	else {
//		//原roi扩大一圈
//		cv::Rect maskmaskdilate;
//		maskmaskdilate.x = max(this->maskrect_Assist.x - 2, 0.0);
//		maskmaskdilate.y = max(this->maskrect_Assist.y - 2, 0.0);
//		maskmaskdilate.width = min(this->maskrect_Assist.x + this->maskrect_Assist.width + 2, 1.0*Template_->Width) - maskmaskdilate.x;
//		maskmaskdilate.height = min(this->maskrect_Assist.y + this->maskrect_Assist.height + 2, 1.0*Template_->Height) - maskmaskdilate.y;
//		int movex = this->maskrect_Assist.x - maskmaskdilate.x;
//		int movey = this->maskrect_Assist.y - maskmaskdilate.y;
//		roi_comparetodilate = cv::Rect(movex, movey, this->maskrect_Assist.width, this->maskrect_Assist.height);
//
//
//
//		//
//		int heightcut = maskmaskdilate.height;
//		int widthcut = maskmaskdilate.width;
//		template_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//		mask_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
//
//		//抠图
//		for (int r = 0; r < heightcut; r++) {
//			uchar* datatemplate = Template_->Data + int(r + maskmaskdilate.y)*Template_->Stride;
//			uchar* datatemplatecut = template_cut.ptr<uchar>(r);
//			//
//			uchar* datamask = Mask_->Data + int(r + maskmaskdilate.y)*Mask_->Stride;
//			uchar* datamaskcut = mask_cut.ptr<uchar>(r);
//			//
//			int c = 0;
//			for (; c < widthcut - 15; c += 16)
//			{
//				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datatemplate + (int)maskmaskdilate.x + c));
//				_mm_storeu_si128((__m128i *)(datatemplatecut + c), p1aL_input);
//				//
//				__m128i p1aL_inputmask = _mm_loadu_si128((__m128i *)(datamask + (int)maskmaskdilate.x + c));
//				_mm_storeu_si128((__m128i *)(datamaskcut + c), p1aL_inputmask);
//			}
//			for (; c < widthcut; c++) {
//				datatemplatecut[c] = datatemplate[c + (int)maskmaskdilate.x];
//				//
//				datamaskcut[c] = datamask[c + (int)maskmaskdilate.x];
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
//	NumLevelsOut = this->NumLevels_train;
//	//【0】准备工作1
//	int Status = TM_STATUS_OK;
//	if (Template->Stride / Template->Width != 1) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((NumLevelsOut < 0) || (NumLevelsOut > 15)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (this->AngleExtent_train < 0) {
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
//	if (this->AngleStep_train < 0)			this->AngleStep_train = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
//	if (this->AngleStep_train > 11.25f)		this->AngleStep_train = 11.25f;
//	if (this->AngleExtent_train >= 360)		this->AngleExtent_train = 360;
//	if (this->ScaleMin_train < 0)			this->ScaleMin_train = 0;
//	if (this->ScaleMax_train > 10)			this->ScaleMax_train = 10;
//	if (this->ScaleMax_train < ScaleMin_train)	this->ScaleMax_train = this->ScaleMin_train;
//	if (this->ScaleStep_train < 0)			this->ScaleStep_train = 0.0f;
//	//
//	bool HasMask = (Mask != NULL);
//	//
//	int AutoThreshold = 0;
//	if ((this->LowThreshold_train == 0) || (this->HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
//	{
//		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
//		AutoThreshold = 1.0*AutoThreshold / 5.656 * 2;
//	}
//	if (this->HighThreshold_train == 0)			this->HighThreshold_train = AutoThreshold;
//	if (this->LowThreshold_train == 0)			this->LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
//	if (this->MinContrast_train == 0)			this->MinContrast_train = this->HighThreshold_train / 4;
//	this->MinContrast_train = TM_Max(this->MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
//	/////zhangyuantest：取消对特征阈值设置上下限
//	//this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 4, 200);
//	//this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 4, 200);
//	this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 0, 255);
//	this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 0, 255);
//
//
//	this->MinContrast_train = TM_ClampI(this->MinContrast_train, 0, 100);
//	if (this->LowThreshold_train > this->HighThreshold_train)		this->HighThreshold_train = this->LowThreshold_train;
//	if (this->MinContrast_train > this->LowThreshold_train)			this->MinContrast_train = this->LowThreshold_train;			//	最小对比度不能比低阈值还小
//
//	int AutoLevel = TM_GetAutoPyramidLevelS(*Template);
//	if (NumLevelsOut > AutoLevel)
//		NumLevelsOut = AutoLevel;	// + 1								//	最大只能是自动层数+1
//	if (NumLevelsOut == 0)
//		NumLevelsOut = AutoLevel;										//	如果设置为0，则使用自动层数
//	if (this->AngleStep_train == 0)
//		this->AngleStep_train = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
//	//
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
//	//	校正角度参数，其核心目的是让0角度的图一定要被搜索到，毕竟不旋转的目标还是很常见的
//	TM_CorrectAngle(this->AngleStart_train, this->AngleExtent_train, this->AngleStep_train);
//	SM->Flag = 20230202;
//	SM->NumLevels = SM->Reserved = NumLevelsOut;
//	SM->AutoLevels = AutoLevel;
//	SM->AngleStart = this->AngleStart_train;
//	SM->AngleExtent = this->AngleExtent_train;
//	SM->AngleStep = this->AngleStep_train;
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
//	PyramidT = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	PyramidB = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	PyramidM = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
//	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
//	if (SM->Node == NULL || SM->Contours == NULL || PyramidT == NULL || PyramidB == NULL || PyramidM == NULL || TemplateB.Data == NULL) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//	std::memcpy(TemplateB.Data, Template->Data, Template->Height*Template->Stride);
//
//
//	////zhangyuantest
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
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//	Status = TM_CreateGaussPyramid(*Template, PyramidT, NumLevelsOut, false);
//	//zhangyuantest:计算roi_comparetodilate在各层金字塔上的相对框
//	vector<cv::Rect> roi_comparetodilate_Pyramid;
//	for (int Y = 0; Y < NumLevelsOut; Y++) {
//		if (Y == 0) {
//			roi_comparetodilate_Pyramid.push_back(roi_comparetodilate);
//		}
//		else {
//			cv::Rect recttemp;
//			TM_GetPyramidRect(roi_comparetodilate, Y, recttemp);
//			//
//			roi_comparetodilate_Pyramid.push_back(recttemp);
//		}
//	}
//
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
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//	Status = TM_CreateGaussPyramid(TemplateB, PyramidB, NumLevelsOut, false);
//	//
//	if (Status != TM_STATUS_OK) {
//		//
//		this->Clear_Shape_Model();
//		//
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			std::free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			std::free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//		Status = TM_CreateGaussPyramid(*Mask, PyramidM, NumLevelsOut, false);
//		//
//		if (Status != TM_STATUS_OK) {
//			//
//			this->Clear_Shape_Model();
//			//
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				std::free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				std::free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				std::free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//		for (int Y = 0; Y < NumLevelsOut; Y++)
//		{
//			Status = TM_Threshold(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride, 127);		//	高斯金字塔是个平滑的过程，必然会产生非黑白的像素，因此这里大于127，就设置为白色了，看是否有必要了
//			//
//			if (Status != TM_STATUS_OK) {
//				//
//				this->Clear_Shape_Model();
//				//
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//		memset(PyramidM, 0, NumLevelsOut * sizeof(HBitmap));
//	}
//
//
//
//
//	//【6】为基础模版增加一些和尺度相关的信息
//	SM->ScaleRMin = this->ScaleMin_train;
//	SM->ScaleRMax = this->ScaleMax_train;
//	SM->ScaleRStep = this->ScaleStep_train;
//	if (this->ScaleStep_train < Accurateness)		//zhangyuan:this->ScaleStep_train == 0	自动进行计算，浮点的比较？？？
//	{
//		// 计算合适的尺度步长，并且取行和列方向步长的小值，这样可保证得到的结果的稳定性
//		Status = TM_GetAutoScaleStep(PyramidT[0], PyramidB[0], PyramidM[0], SM->ScaleRStep, SM->ScaleCStep);
//		//
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//			//
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				std::free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				std::free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				std::free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//		//
//		SM->ScaleRStep = TM_Min(SM->ScaleRStep, SM->ScaleCStep);
//	}
//	//校正步长以及范围，保证未缩放大小的值一定要被检索到
//	TM_CorrectScale(SM->ScaleRMin, SM->ScaleRMax, SM->ScaleRStep);
//	SM->ScaleCMin = SM->ScaleRMin;		//	C 方向的参数没有用，但是还是幅值下
//	SM->ScaleCMax = SM->ScaleRMax;
//	SM->ScaleCStep = SM->ScaleRStep;
//	//
//	int AngleAmount = (int)(SM->AngleExtent / SM->AngleStep) + 1;						//	要不要+1呢
//	int ScaleRAmount = (int)((SM->ScaleRMax - SM->ScaleRMin) / SM->ScaleRStep) + 1;
//	int ScaleCAmount = ScaleRAmount;				//	未使用，只是为了好看
//	//
//	for (int Y = 0; Y < NumLevelsOut; Y++)
//	{
//		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
//		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)Y)), 5);
//		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)Y)), 5);
//		SM->Node[Y].Width = PyramidT[Y].Width;
//		SM->Node[Y].Height = PyramidT[Y].Height;
//		SM->Node[Y].AngleAmount = AngleAmount;
//		SM->Node[Y].ScaleRAmount = ScaleRAmount;
//		SM->Node[Y].ScaleCAmount = ScaleCAmount;
//		SM->Node[Y].Reserved = -1;
//
//		//	使用共同的创建轮廓的函数,注意每一层的最小组件数量也要相应的减少
//		//Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, this->Optimization_train, this->MinComponentSize_train >> Y, SM->Contours[Y], roi_comparetodilate_Pyramid[Y]);
//
//
//		Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, min(Y*2,8), this->MinComponentSize_train >> Y, SM->Contours[Y], roi_comparetodilate_Pyramid[Y]);
//
//
//
//
//		//	如果返回的错误是没有足够的特征点或者是特征点已经少于20个像素了，并且不是第一层金字塔，那么我们就修改自动色阶的值
//		//	为上一层的值，而为了避免重新分配已经好的内存，我们不去重新分配了（重新分配内存如果失败，不好去弄内存释放的工作的)
//		//	而是直接用Reserved变量保存前面计算的NumLevels，这样在释放内存的时候用这个Reserved变量，就可以了，这是个临时的解决方案
//		//	如果是第一层金字塔，则返货错误值
//		if ((Status == TM_STATUS_SM_NOTENOUGHFEATURES) || (SM->Contours[Y].PointAmount < 20))
//		{
//			if (Y != 0)
//			{
//				SM->Reserved = NumLevelsOut;		//	保存旧的值
//				SM->NumLevels = NumLevelsOut = Y;	//	设置为上一层的的值
//				Status = TM_STATUS_OK;			//	恢复当前的程序状态
//				break;							//	可以退出了，没必要在继续往下计算
//			}
//			else
//			{
//				SM->Reserved = NumLevelsOut;		//	保存旧的值
//				SM->NumLevels = NumLevelsOut = 0;	//	
//				Status = TM_STATUS_SM_NOTENOUGHFEATURES;			//	设定返回的错误码
//				//
//				{
//					this->Clear_Shape_Model();
//					if (PyramidT != NULL)			//	这个无论如何都是要释放的
//					{
//						TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//						std::free(PyramidT);
//					}
//					if (PyramidB != NULL)			//	这个无论如何都是要释放的
//					{
//						TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//						std::free(PyramidB);
//					}
//					if (PyramidM != NULL)			//	这个无论如何都是要释放的
//					{
//						if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				std::free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				std::free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				std::free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//		//
//		SM->Node[Y].Angle = (float *)calloc(SM->Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
//		SM->Node[Y].ScaleR = (float *)calloc(SM->Node[Y].ScaleRAmount, sizeof(float));
//		SM->Node[Y].ScaleC = NULL;														//	不要去分配他
//		if (SM->Node[Y].Angle == NULL || SM->Node[Y].ScaleR == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;
//			//
//			{
//				this->Clear_Shape_Model();
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					std::free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//		//
//		if (Y == 0)
//		{
//			for (int X = 0; X < AngleAmount; X++)
//			{
//				SM->Node[Y].Angle[X] = SM->AngleStart + X * SM->AngleStep;				//	最顶层的角度，按AngleStep进行量化
//			}
//			for (int X = 0; X < ScaleRAmount; X++)
//			{
//				SM->Node[Y].ScaleR[X] = SM->ScaleRMin + X * SM->ScaleRStep;				//	最顶层的缩放值，按照ScaleRStep进行缩放
//			}
//		}
//		else
//		{
//			for (int X = 0; X < AngleAmount; X++)
//			{
//				SM->Node[Y].Angle[X] = SM->Node[Y - 1].Angle[X * 2];			//	事实证明还是这样的结果最稳定，曾尝试当上一层角度数量为偶数时，求平均值，为奇数时，取整值，结果不好
//			}
//			for (int X = 0; X < ScaleRAmount; X++)
//			{
//				SM->Node[Y].ScaleR[X] = SM->Node[Y - 1].ScaleR[X * 2];;
//			}
//		}
//
//		//	如果不预生成数据，从理论上说我们是不需要分配这个部分的内存的，但是为了后续的方便，我们在创建时分配他
//		//	这样我们可以用这个结构里的除了那几个指针之外的其他的数据（比如在合适的地方填充，然后可以后续调用）
//		//	注意这里的数量为：	量化后的角度数量 *  尺度数量
//		SM->Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(SM->Node[Y].AngleAmount * SM->Node[Y].ScaleRAmount, sizeof(Shape_RotatedTemplate));
//		//
//		if (SM->Node[Y].NSRT == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;
//			//
//			{
//				this->Clear_Shape_Model();
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					std::free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)std::free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//
//		//	预生成数据
//		if (this->Pregeneration_train != 0)
//		{
//			//#pragma omp parallel for
//			//	二个维度的模型数据文件
//			for (int J = 0; J < AngleAmount; J++)
//			{
//				int Index = J * ScaleRAmount;
//				for (int I = 0; I < ScaleRAmount; I++)
//				{
//					//	注意，ScaleR 和  ScaleC 参数需要写成相同的值。
//					int StatusOmp = TM_GetRotateImageInfo_WithBaseInfo(SM->Contours[Y], SM->Node[Y].Angle[J], SM->Node[Y].ScaleR[I], SM->Node[Y].ScaleR[I], true, true, SM->Node[Y].NSRT[Index + I]);
//					Status += StatusOmp;						//	omp语句里不容许goto语法，因此，我没用状态的返回值相加，也可以判断计算过程是否有失败的
//				}
//			}
//			if (Status != TM_STATUS_OK) {
//				//
//				this->Clear_Shape_Model();
//				//
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					std::free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					std::free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					std::free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//		else
//		{
//			//	Do nothing
//		}
//
//
//
//		AngleAmount = (AngleAmount + 1) >> 1;			//	下一层的角度寻找的角度数量要减一半， +1这样就不会出现角度数量为0的情况了，
//		ScaleRAmount = (ScaleRAmount + 1) >> 1;
//		ScaleCAmount = (ScaleCAmount + 1) >> 1;
//	}
//	//FreeMemory:
//	if (Status != TM_STATUS_OK) {
//		this->Clear_Shape_Model();
//	}
//	if (PyramidT != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//		std::free(PyramidT);
//	}
//	if (PyramidB != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//		std::free(PyramidB);
//	}
//	if (PyramidM != NULL)			//	这个无论如何都是要释放的
//	{
//		if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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















int PMAlignTool::Create_Scaled_Shape_Model(HBitmap *Template_, HBitmap *Mask_, int& NumLevelsOut)
{
	//////zhangyuantest
	start = static_cast<double>(cv::getTickCount());
	__m128i outsidesrli = _mm_srli_epi16(zero, 8);



	if (this->isrunning == 1) {
		return TM_STATUS_IsRunning;
	}
	//防冲突标志位
	this->istraining = 1;


	////zhangyuantest:在这里截取小图
	//记录原始roi相对于扩展后roi的相对框（用于同步做金字塔）
	this->roi_comparetodilate = cv::Rect(0, 0, Template_->Width, Template_->Height);
	//
	HBitmap* Template = new HBitmap();
	HBitmap* Mask = new HBitmap();
	cv::Mat template_cut, mask_cut;
	if (this->flagMask_Assist == 0) {
		Template = Template_;
		Mask = Mask_;
	}
	else {
		//原roi扩大一圈
		cv::Rect maskmaskdilate;
		maskmaskdilate.x = max(this->maskrect_Assist.x - 2, 0.0);
		maskmaskdilate.y = max(this->maskrect_Assist.y - 2, 0.0);
		maskmaskdilate.width = min(this->maskrect_Assist.x + this->maskrect_Assist.width + 2, 1.0*Template_->Width) - maskmaskdilate.x;
		maskmaskdilate.height = min(this->maskrect_Assist.y + this->maskrect_Assist.height + 2, 1.0*Template_->Height) - maskmaskdilate.y;
		int movex = this->maskrect_Assist.x - maskmaskdilate.x;
		int movey = this->maskrect_Assist.y - maskmaskdilate.y;
		roi_comparetodilate = cv::Rect(movex, movey, this->maskrect_Assist.width, this->maskrect_Assist.height);



		//
		int heightcut = maskmaskdilate.height;
		int widthcut = maskmaskdilate.width;
		template_cut = cv::Mat(heightcut, widthcut, CV_8UC1);
		mask_cut = cv::Mat(heightcut, widthcut, CV_8UC1);

		//抠图
		for (int r = 0; r < heightcut; r++) {
			uchar* datatemplate = Template_->Data + int(r + maskmaskdilate.y)*Template_->Stride;
			uchar* datatemplatecut = template_cut.ptr<uchar>(r);
			//
			uchar* datamask = Mask_->Data + int(r + maskmaskdilate.y)*Mask_->Stride;
			uchar* datamaskcut = mask_cut.ptr<uchar>(r);
			//
			int c = 0;
			for (; c < widthcut - 15; c += 16)
			{
				__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datatemplate + (int)maskmaskdilate.x + c));
				_mm_storeu_si128((__m128i *)(datatemplatecut + c), p1aL_input);
				//
				__m128i p1aL_inputmask = _mm_loadu_si128((__m128i *)(datamask + (int)maskmaskdilate.x + c));
				_mm_storeu_si128((__m128i *)(datamaskcut + c), p1aL_inputmask);
			}
			for (; c < widthcut; c++) {
				datatemplatecut[c] = datatemplate[c + (int)maskmaskdilate.x];
				//
				datamaskcut[c] = datamask[c + (int)maskmaskdilate.x];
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




	NumLevelsOut = this->NumLevels_train;
	//【0】准备工作1
	int Status = TM_STATUS_OK;
	if (Template->Stride / Template->Width != 1) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((NumLevelsOut < 0) || (NumLevelsOut > 15)) {
		this->istraining = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (this->AngleExtent_train < 0) {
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
	if (this->AngleStep_train < 0)			this->AngleStep_train = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
	if (this->AngleStep_train > 11.25f)		this->AngleStep_train = 11.25f;
	if (this->AngleExtent_train >= 360)		this->AngleExtent_train = 360;
	if (this->ScaleMin_train < 0)			this->ScaleMin_train = 0;
	if (this->ScaleMax_train > 10)			this->ScaleMax_train = 10;
	if (this->ScaleMax_train < ScaleMin_train)	this->ScaleMax_train = this->ScaleMin_train;
	if (this->ScaleStep_train < 0)			this->ScaleStep_train = 0.0f;
	//
	bool HasMask = (Mask != NULL);
	//
	int AutoThreshold = 0;
	if ((this->LowThreshold_train == 0) || (this->HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
	{
		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
		AutoThreshold = 1.0*AutoThreshold / 5.656 * 2;
	}
	if (this->HighThreshold_train == 0)			this->HighThreshold_train = AutoThreshold;
	if (this->LowThreshold_train == 0)			this->LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
	if (this->MinContrast_train == 0)			this->MinContrast_train = this->HighThreshold_train / 4;
	this->MinContrast_train = TM_Max(this->MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
	/////zhangyuantest：取消对特征阈值设置上下限
	//this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 4, 200);
	//this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 4, 200);
	this->LowThreshold_train = TM_ClampI(this->LowThreshold_train, 0, 255);
	this->HighThreshold_train = TM_ClampI(this->HighThreshold_train, 0, 255);


	this->MinContrast_train = TM_ClampI(this->MinContrast_train, 0, 100);
	if (this->LowThreshold_train > this->HighThreshold_train)		this->HighThreshold_train = this->LowThreshold_train;
	if (this->MinContrast_train > this->LowThreshold_train)			this->MinContrast_train = this->LowThreshold_train;			//	最小对比度不能比低阈值还小

	int AutoLevel = TM_GetAutoPyramidLevelS(*Template);
	if (NumLevelsOut > AutoLevel)
		NumLevelsOut = AutoLevel;	// + 1								//	最大只能是自动层数+1
	if (NumLevelsOut == 0)
		NumLevelsOut = AutoLevel;										//	如果设置为0，则使用自动层数
	if (this->AngleStep_train == 0)
		this->AngleStep_train = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
	//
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
	//	校正角度参数，其核心目的是让0角度的图一定要被搜索到，毕竟不旋转的目标还是很常见的
	TM_CorrectAngle(this->AngleStart_train, this->AngleExtent_train, this->AngleStep_train);
	SM->Flag = 20230202;
	SM->NumLevels = SM->Reserved = NumLevelsOut;
	SM->AutoLevels = AutoLevel;
	SM->AngleStart = this->AngleStart_train;
	SM->AngleExtent = this->AngleExtent_train;
	SM->AngleStep = this->AngleStep_train;
	SM->Width = Template->Width;
	SM->Height = Template->Height;
	SM->LowThreshold = this->LowThreshold_train;
	SM->HighThreshold = this->HighThreshold_train;
	SM->MinContrast = this->MinContrast_train;
	SM->Metric = this->Metric_train;
	SM->MinComponentSize = this->MinComponentSize_train;
	SM->Pregeneration = this->Pregeneration_train;
	//包含粗糙和精细和全部三层
	SM->Node = (Shape_Node *)calloc(3, sizeof(Shape_Node));
	SM->Contours = (Shape_Contours *)calloc(3, sizeof(Shape_Contours));
	if (SM->Node == NULL || SM->Contours == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		this->Clear_Shape_Model();
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}
	//
	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
	if (TemplateB.Data == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
	std::memcpy(TemplateB.Data, Template->Data, Template->Height*Template->Stride);
	//
	if (Status != TM_STATUS_OK) {
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}






	//【zhangyuantest】
	//[1]计算可能的粗糙颗粒度和精细颗粒度取值
	//极限状态要保证训练小图的短边尺寸大于一个值，比如64
	int GranularityMax = max(min(Template->Height, Template->Width) / 16,1);
	//计算颗粒度从1取值到GranularityMax，每种情况下的特征点情况
	HBitmap *PyramidT__ = (HBitmap *)calloc(GranularityMax, sizeof(HBitmap));
	HBitmap *PyramidB__ = (HBitmap *)calloc(GranularityMax, sizeof(HBitmap));
	HBitmap *PyramidM__ = (HBitmap *)calloc(GranularityMax, sizeof(HBitmap));
	if (PyramidT__ == NULL || PyramidB__ == NULL || PyramidM__ == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		this->Clear_Shape_Model();
		//
		if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
			std::free(PyramidT__);
		}
		if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
			std::free(PyramidB__);
		}
		if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
			std::free(PyramidM__);
		}
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}
	//计算各个颗粒度取值下的Template
	TM_CreateGaussResizeImage(*Template, PyramidT__, GranularityMax);
	vector<cv::Rect> roi_comparetodilate_Pyramid;
	vector<cv::Point2f> granularityoffset_Pyramid;
	cv::Point2f roicenter_orin;
	for (int Y = 0; Y < GranularityMax; Y++) {
		if (Y == 0) {
			roi_comparetodilate_Pyramid.push_back(roi_comparetodilate);
			//
			roicenter_orin = cv::Point2f(roi_comparetodilate.x + roi_comparetodilate.width / 2, roi_comparetodilate.y + roi_comparetodilate.height / 2);
			granularityoffset_Pyramid.push_back(cv::Point2f(0, 0));
		}
		else {
			cv::Rect recttemp;
			TM_GetResizeRect(roi_comparetodilate, Y + 1, recttemp);
			roi_comparetodilate_Pyramid.push_back(recttemp);
			//
			cv::Point t((int(roicenter_orin.x) / (Y + 1)+0.5)* (Y + 1),( int(roicenter_orin.y) / (Y + 1)+0.5)* (Y + 1));
			granularityoffset_Pyramid.push_back(roicenter_orin - cv::Point2f(t));
			//
			//granularityoffset_Pyramid.push_back(roicenter_orin - cv::Point2f(1.0*(Y + 1)*(recttemp.x + recttemp.width/2+0.5), 1.0*(Y + 1)* (recttemp.y + recttemp.height/2+0.5)));
		}
	}
	//计算各个颗粒度取值下的TemplateB
	TM_CreateGaussResizeImage(TemplateB, PyramidB__, GranularityMax);
	//计算各个颗粒度取值下的掩膜图
	if (HasMask == true)
	{
		Status = TM_CreateGaussResizeImage(*Mask, PyramidM__, GranularityMax);
		//
		if (Status != TM_STATUS_OK) {
			//
			this->Clear_Shape_Model();
			//
			if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
				std::free(PyramidT__);
			}
			if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
				std::free(PyramidB__);
			}
			if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
				std::free(PyramidM__);
			}
			//
			if (PyramidT != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
				std::free(PyramidT);
			}
			if (PyramidB != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
				std::free(PyramidB);
			}
			if (PyramidM != NULL)			//	这个无论如何都是要释放的
			{
				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
				std::free(PyramidM);
			}
			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
			//
			this->istraining = 0;
			return Status;
		}
		for (int Y = 0; Y < GranularityMax; Y++)
		{
			Status = TM_Threshold(PyramidM__[Y].Data, PyramidM__[Y].Data, PyramidM__[Y].Width, PyramidM__[Y].Height, PyramidM__[Y].Stride, 127);		//	高斯金字塔是个平滑的过程，必然会产生非黑白的像素，因此这里大于127，就设置为白色了，看是否有必要了
			//
			if (Status != TM_STATUS_OK) {
				//
				this->Clear_Shape_Model();
				//
				if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
					std::free(PyramidT__);
				}
				if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
					std::free(PyramidB__);
				}
				if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
					std::free(PyramidM__);
				}
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}


			Status = TM_Dilate_3x3(PyramidM__[Y].Data, PyramidM__[Y].Data, PyramidM__[Y].Width, PyramidM__[Y].Height, PyramidM__[Y].Stride);	//	边缘还要稍微做点扩展
			//
			if (Status != TM_STATUS_OK) {
				this->Clear_Shape_Model();
				//
				if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
					std::free(PyramidT__);
				}
				if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
					std::free(PyramidB__);
				}
				if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
					std::free(PyramidM__);
				}
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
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
		memset(PyramidM, 0, GranularityMax * sizeof(HBitmap));
	}
	//
	////zhangyuantest
	//vector<cv::Mat> PyramidTmats;
	//vector<cv::Mat> PyramidBTmats;
	//vector<cv::Mat> PyramidMTmats;
	//for (int Y = 0; Y < GranularityMax; Y++) {
	//	PyramidTmats.push_back(cv::Mat(PyramidT[Y].Height, PyramidT[Y].Width, CV_8UC1, PyramidT[Y].Data, PyramidT[Y].Stride));
	//	PyramidBTmats.push_back(cv::Mat(PyramidB[Y].Height, PyramidB[Y].Width, CV_8UC1, PyramidB[Y].Data, PyramidB[Y].Stride));
	//	PyramidMTmats.push_back(cv::Mat(PyramidM[Y].Height, PyramidM[Y].Width, CV_8UC1, PyramidM[Y].Data, PyramidM[Y].Stride));
	//}
	//
	Shape_Model*SM__ = (Shape_Model *)calloc(1, sizeof(Shape_Model));		//	用calloc分配，清零
	if (SM__ == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		this->Clear_Shape_Model();
		//
		this->istraining = 0;
		return Status;
	}
	SM__->Node = (Shape_Node *)calloc(GranularityMax, sizeof(Shape_Node));
	SM__->Contours = (Shape_Contours *)calloc(GranularityMax, sizeof(Shape_Contours));
	if (SM__->Node == NULL || SM__->Contours == NULL) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		this->Clear_Shape_Model();
		this->Clear_Shape_Model(SM__,1,GranularityMax);
		//
		if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
			std::free(PyramidT__);
		}
		if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
			std::free(PyramidB__);
		}
		if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
			std::free(PyramidM__);
		}
		//
		if (PyramidT != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidT, GranularityMax, false);
			std::free(PyramidT);
		}
		if (PyramidB != NULL)			//	这个无论如何都是要释放的
		{
			TM_FreeGaussPyramid(PyramidB, GranularityMax, false);
			std::free(PyramidB);
		}
		if (PyramidM != NULL)			//	这个无论如何都是要释放的
		{
			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, GranularityMax, false);
			std::free(PyramidM);
		}
		if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
		//
		this->istraining = 0;
		return Status;
	}
	//计算各个颗粒度下的特征点
	vector<int> NumFeature_Levels(GranularityMax);
	for (int Y = 0; Y < GranularityMax; Y++)
	{
		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)Y)), 5);
		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)Y)), 5);
		SM__->Node[Y].Width = PyramidT__[Y].Width;
		SM__->Node[Y].Height = PyramidT__[Y].Height;
		//SM->Node[Y].AngleAmount = AngleAmount;
		//SM->Node[Y].ScaleRAmount = ScaleRAmount;
		//SM->Node[Y].ScaleCAmount = ScaleCAmount;
		SM__->Node[Y].Reserved = -1;

		//	使用共同的创建轮廓的函数,注意每一层的最小组件数量也要相应的减少
		Status = IM_Create_Shape_Model_Contours_none(PyramidT__[Y], PyramidB__[Y], PyramidM__[Y], NewLowContrast, NewHighContrast, this->Optimization_train, this->MinComponentSize_train >> Y, SM__->Contours[Y], roi_comparetodilate_Pyramid[Y],Y+1);
		NumFeature_Levels[Y] = SM__->Contours[Y].PointAmount;
	}
	//
	int GranularityFine = GranularityMax;
	int  GranularityRough = GranularityMax;
	for (int Y = GranularityMax - 1; Y >= 0; Y--) {
		if (NumFeature_Levels[Y] >= min(max(NumFeature_Levels[0]*0.25,100.0),500.0) && GranularityRough == GranularityMax) {
			GranularityRough = Y + 1;
		}
		if (NumFeature_Levels[Y] >= min(max(NumFeature_Levels[0] * 0.5,200.0),1000.0) && GranularityFine == GranularityMax) {
			GranularityFine = Y + 1;
		}
	}
	//

	////////zhangyuantest
	//GranularityFine =2;
	//GranularityRough =4;


	this-> GranularityTrain = {max(GranularityRough,1) ,max(1,GranularityFine),1 };
	//this->GranularityTrain = { 8,4,1 };


	//【zhangyuantest】在SM中记录下精细和粗糙两层特征信息
	//为基础模版增加一些和尺度相关的信息,保证未缩放大小的值一定要被检索到
	SM->ScaleRMin = this->ScaleMin_train;
	SM->ScaleRMax = this->ScaleMax_train;
	SM->ScaleRStep = this->ScaleStep_train;
	if (this->ScaleStep_train < Accurateness) {
		// 计算合适的尺度步长，并且取行和列方向步长的小值，这样可保证得到的结果的稳定性
		Status = TM_GetAutoScaleStep(PyramidT__[0], PyramidB__[0], PyramidM__[0], SM->ScaleRStep, SM->ScaleCStep);
		//
		if (Status != TM_STATUS_OK) {
			this->Clear_Shape_Model();
			this->Clear_Shape_Model(SM__,1, GranularityMax);
			//
			if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
				std::free(PyramidT__);
			}
			if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
				std::free(PyramidB__);
			}
			if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
				std::free(PyramidM__);
			}
			//
			if (PyramidT != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
				std::free(PyramidT);
			}
			if (PyramidB != NULL)			//	这个无论如何都是要释放的
			{
				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
				std::free(PyramidB);
			}
			if (PyramidM != NULL)			//	这个无论如何都是要释放的
			{
				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
				std::free(PyramidM);
			}
			if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
			//
			this->istraining = 0;
			return Status;
		}
		//
		SM->ScaleRStep = TM_Min(SM->ScaleRStep, SM->ScaleCStep);
	}
	TM_CorrectScale(SM->ScaleRMin, SM->ScaleRMax, SM->ScaleRStep);
	SM->ScaleCMin = SM->ScaleRMin;		//	C 方向的参数没有用，但是还是幅值下
	SM->ScaleCMax = SM->ScaleRMax;
	SM->ScaleCStep = SM->ScaleRStep;
	//
	int AngleAmount = (int)(SM->AngleExtent / SM->AngleStep) + 1;						//	要不要+1呢
	int ScaleRAmount = (int)((SM->ScaleRMax - SM->ScaleRMin) / SM->ScaleRStep) + 1;
	int ScaleCAmount = ScaleRAmount;				//	未使用，只是为了好看
	//
	//记录粗糙颗粒度信息
	this->roi__Pyramids.clear();
	this->GranularityOffset.clear();

	for (int i = 2; i >=0; i--) {
		int Y = GranularityTrain[i];   //当前颗粒度为Y
		//
		this->roi__Pyramids.push_back(roi_comparetodilate_Pyramid[Y-1]);
		this->GranularityOffset.push_back(granularityoffset_Pyramid[Y - 1]);
		//
		int NewLowContrast = TM_Max((int)(this->LowThreshold_train * powf(0.95f, (float)Y)), 5);
		int NewHighContrast = TM_Max((int)(this->HighThreshold_train * powf(0.95f, (float)Y)), 5);
		SM->Node[i]= SM__->Node[Y-1];
		SM->Node[i].AngleAmount = AngleAmount;
		SM->Node[i].ScaleRAmount = ScaleRAmount;
		SM->Node[i].ScaleCAmount = ScaleCAmount;
		//
		SM->Contours[i].PosX = new float[SM__->Contours[Y - 1].PointAmount];
		SM->Contours[i].PosY = new float[SM__->Contours[Y - 1].PointAmount];
		SM->Contours[i].Angle = new float[SM__->Contours[Y - 1].PointAmount];
		std::memcpy(SM->Contours[i].PosX, SM__->Contours[Y - 1].PosX, SM__->Contours[Y - 1].PointAmount * sizeof(float));
		std::memcpy(SM->Contours[i].PosY, SM__->Contours[Y - 1].PosY, SM__->Contours[Y - 1].PointAmount * sizeof(float));
		std::memcpy(SM->Contours[i].Angle, SM__->Contours[Y - 1].Angle, SM__->Contours[Y - 1].PointAmount * sizeof(float));
		SM->Contours[i].Width = SM__->Contours[Y - 1].Width;
		SM->Contours[i].Height = SM__->Contours[Y - 1].Height;
		SM->Contours[i].PointAmount = SM__->Contours[Y - 1].PointAmount;
		SM->Contours[i].Rect = SM__->Contours[Y - 1].Rect;
		//
		SM->Node[i].Angle = (float *)calloc(SM->Node[i].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
		SM->Node[i].ScaleR = (float *)calloc(SM->Node[i].ScaleRAmount, sizeof(float));
		//SM->Node[i].ScaleC = (float *)calloc(SM->Node[i].ScaleRAmount, sizeof(float));;														//	不要去分配他
		if (SM->Node[i].Angle == NULL || SM->Node[i].ScaleR == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			{
				this->Clear_Shape_Model();
				this->Clear_Shape_Model(SM__, 1, GranularityMax);
				//
				if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
					std::free(PyramidT__);
				}
				if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
					std::free(PyramidB__);
				}
				if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
					std::free(PyramidM__);
				}
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}
		}
		//
		for (int X = 0; X < AngleAmount; X++)
		{
			SM->Node[i].Angle[X] = SM->AngleStart + X * SM->AngleStep;				//	最顶层的角度，按AngleStep进行量化
		}
		for (int X = 0; X < ScaleRAmount; X++)
		{
			SM->Node[i].ScaleR[X] = SM->ScaleRMin + X * SM->ScaleRStep;				//	最顶层的缩放值，按照ScaleRStep进行缩放
		}




		//////////////////
		if (i == 2)
		{
			for (int X = 0; X < AngleAmount; X++)
			{
				SM->Node[i].Angle[X] = SM->AngleStart + X * SM->AngleStep;				//	最顶层的角度，按AngleStep进行量化
			}
			for (int X = 0; X < ScaleRAmount; X++)
			{
				SM->Node[i].ScaleR[X] = SM->ScaleRMin + X * SM->ScaleRStep;				//	最顶层的缩放值，按照ScaleRStep进行缩放
			}
		}
		else
		{
			for (int X = 0; X < AngleAmount; X++)
			{
				SM->Node[i].Angle[X] = SM->Node[i + 1].Angle[X *  int(sqrt(int(this->GranularityTrain[i] / this->GranularityTrain[i + 1])))];			//	事实证明还是这样的结果最稳定，曾尝试当上一层角度数量为偶数时，求平均值，为奇数时，取整值，结果不好
			}
			for (int X = 0; X < ScaleRAmount; X++)
			{
				SM->Node[i].ScaleR[X] = SM->Node[i + 1].ScaleR[X *  int(sqrt(int(this->GranularityTrain[i] / this->GranularityTrain[i + 1])))];;
			}
		}








		//	如果不预生成数据，从理论上说我们是不需要分配这个部分的内存的，但是为了后续的方便，我们在创建时分配他
		//	这样我们可以用这个结构里的除了那几个指针之外的其他的数据（比如在合适的地方填充，然后可以后续调用）
		//	注意这里的数量为：	量化后的角度数量 *  尺度数量
		SM->Node[i].NSRT = (Shape_RotatedTemplate *)calloc(SM->Node[i].AngleAmount * SM->Node[i].ScaleRAmount, sizeof(Shape_RotatedTemplate));
		//
		if (SM->Node[i].NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			{
				this->Clear_Shape_Model();
				this->Clear_Shape_Model(SM__, 1, GranularityMax);
				//
				if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
					std::free(PyramidT__);
				}
				if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
					std::free(PyramidB__);
				}
				if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
					std::free(PyramidM__);
				}
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}
		}

		//	预生成数据
		if (this->Pregeneration_train != 0){
			//#pragma omp parallel for
			//	二个维度的模型数据文件
			for (int J = 0; J < AngleAmount; J++)
			{
				int Index = J * ScaleRAmount;
				for (int I = 0; I < ScaleRAmount; I++)
				{
					//	注意，ScaleR 和  ScaleC 参数需要写成相同的值。
					int StatusOmp = TM_GetRotateImageInfo_WithBaseInfo(SM->Contours[i], SM->Node[i].Angle[J], SM->Node[i].ScaleR[I], SM->Node[i].ScaleR[I], true, true, SM->Node[i].NSRT[Index + I]);
					Status += StatusOmp;						//	omp语句里不容许goto语法，因此，我没用状态的返回值相加，也可以判断计算过程是否有失败的
				}
			}
			if (Status != TM_STATUS_OK) {
				//
				this->Clear_Shape_Model();
				this->Clear_Shape_Model(SM__, 1, GranularityMax);
				//
				if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
					std::free(PyramidT__);
				}
				if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
					std::free(PyramidB__);
				}
				if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
					std::free(PyramidM__);
				}
				//
				//
				if (PyramidT != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
					std::free(PyramidT);
				}
				if (PyramidB != NULL)			//	这个无论如何都是要释放的
				{
					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
					std::free(PyramidB);
				}
				if (PyramidM != NULL)			//	这个无论如何都是要释放的
				{
					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
					std::free(PyramidM);
				}
				if (TemplateB.Data != NULL)	std::free(TemplateB.Data);
				//
				this->istraining = 0;
				return Status;
			}
		}
		else{
		}

		//
		AngleAmount = (AngleAmount + 1) >> int(sqrt(int(this->GranularityTrain[i-1] / this->GranularityTrain[i])));			//	下一层的角度寻找的角度数量要减一半， +1这样就不会出现角度数量为0的情况了，
		ScaleRAmount = (ScaleRAmount + 1) >> int(sqrt(int(this->GranularityTrain[i-1] / this->GranularityTrain[i])));
		ScaleCAmount = (ScaleCAmount + 1) >> int(sqrt(int(this->GranularityTrain[i-1] / this->GranularityTrain[i])));
	}



	start = static_cast<double>(cv::getTickCount());


	//FreeMemory:
	if (Status != TM_STATUS_OK) {
		this->Clear_Shape_Model();
	}
	this->Clear_Shape_Model(SM__, 1, GranularityMax);
	//
	if (PyramidT__ != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidT__, NumLevelsOut, false);
		std::free(PyramidT__);
	}
	if (PyramidB__ != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidB__, NumLevelsOut, false);
		std::free(PyramidB__);
	}
	if (PyramidM__ != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidM__, NumLevelsOut, false);
		std::free(PyramidM__);
	}
	//
	if (PyramidT != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
		std::free(PyramidT);
	}
	if (PyramidB != NULL)			//	这个无论如何都是要释放的
	{
		TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
		std::free(PyramidB);
	}
	if (PyramidM != NULL)			//	这个无论如何都是要释放的
	{
		if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
		std::free(PyramidM);
	}
	if (TemplateB.Data != NULL)	std::free(TemplateB.Data);




	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());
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







int PMAlignTool::IM_Create_Shape_Model_Contours(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours, cv::Rect roi)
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
		if (Canny.Data != NULL)		std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)			std::free(PointX);
		if (PointY != NULL)			std::free(PointY);
		if (Angle != NULL)          std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	//Status = TM_Canny_zytest(TemplateB.Data, Canny.Data, Width, Height, Stride, LowThreshold, HighThreshold,3);




	//////zhangyuandebugtest
	cv::Mat srcmat(Height, Width, CV_8UC1, TemplateB.Data, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny.Data, Stride);

	cv::Canny(srcmat, cannymat, LowThreshold*5.6568, HighThreshold*5.6568, 3, true);



	if (Status != TM_STATUS_OK) {
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)	std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}


	Thiningzhangyuan(cannymat);
	//zhangyuantest:roi外的点直接置为0
	for (int r = 0; r < Height; r++) {
		for (int c = 0; c < Width; c++) {
			if (r < roi.y || r >= roi.y + roi.height ||
				c < roi.x || c >= roi.x + roi.width) {
				cannymat.at<uchar>(r, c) = 0;
			}
		}
	}





	//	清除掉小于最小组件尺寸的组件（MinComponentSize为0或1时该函数不会有什么动作的）
	//MinComponentSize = 2;
	Status = TM_ClearComponentLessThanSpecificSize(Canny.Data, Canny.Data, Width, Height, Stride, MinComponentSize);
	if (Status != TM_STATUS_OK) {
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}





	//	获取亚像素精度的坐标
	Status = TM_GetSubPixelPos(Template.Data, Canny.Data, Width, Height, Stride, PointX, PointY, Angle, Amount);
	if (Status != TM_STATUS_OK) {
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}






	////////zhangyuandebugtest
	////
	//cv::Mat contourdisplay0;
	//cv::cvtColor(cannymat, contourdisplay0, cv::COLOR_GRAY2BGR);
	//for (int i = 0; i < Amount; i++) {
	//	contourdisplay0.at<cv::Vec3b>(PointY[i], PointX[i]) = { 0,0,255 };
	//}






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
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)			std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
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
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}
	//	获取特征点的位置和在原图中的梯度角度信息
	{
		unsigned char *First = RowCopy;
		unsigned char *Second = RowCopy + (Width + 2);
		unsigned char *Third = RowCopy + (Width + 2) * 2;

		std::memcpy(Second, Template.Data, 1);
		std::memcpy(Second + 1, Template.Data, Width);												//	拷贝数据到中间位置
		std::memcpy(Second + (Width + 1), Template.Data + (Width - 1), 1);
		std::memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
		std::memcpy(Third, Template.Data + Stride, 1);												//	拷贝第二行数据
		std::memcpy(Third + 1, Template.Data + Stride, Width);
		std::memcpy(Third + (Width + 1), Template.Data + Stride + (Width - 1), 1);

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
				std::memcpy(Third, Second, (Width + 2));
			}
			else
			{
				std::memcpy(Third, Template.Data + (Y + 1) * Stride, 1);
				std::memcpy(Third + 1, Template.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				std::memcpy(Third + (Width + 1), Template.Data + (Y + 1) * Stride + (Width - 1), 1);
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
						Contours.PosX[Index] = PointX[Pos];		// +0.5f	//	X
						Contours.PosY[Index] = PointY[Pos];		//	Y
																	//	使用的Opencv的快速版本fastatan2函数，返回的角度范围是[0,360]度,无论是基于夹角余弦的还是基于归一化梯度的，都可以借用这个角度
						Contours.Angle[Index] = TM_Atan2((float)DeriY, (float)DeriX);// Angle[Pos];			// TM_Atan2(DeriY, DeriX);	
						Index++;
					}
					Pos++;
				}
			}
		}
	}




	////
	//cv::Mat contourdisplay;
	//cv::cvtColor(cannymat, contourdisplay,cv::COLOR_GRAY2BGR);
	//for (int i = 0; i < Contours.PointAmount;i++) {
	//	contourdisplay.at<cv::Vec3b>(Contours.PosY[i], Contours.PosX[i]) = {0,0,255};
	//}


	//zhangyuantest:再筛选一次，去除所有原始roi外的点
	for (int i = 0; i < Contours.PointAmount; i++) {
		Contours.PosX[i] -= roi.x;
		Contours.PosY[i] -= roi.y;
		//
		Contours.Height = roi.height;
		Contours.Width = roi.width;

	}






	//	防止溢出，以及减少数据计算量
	int MaxAmount = Contours.PointAmount, PointAmount = Contours.PointAmount;



	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> Optimization, 128), MaxAmount));

	//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个



	//if (Optimization == TM_Optimization_Point_Reduction_None)			//	全部保留
	//{
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_High)
	//{
	//	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 8, 128), MaxAmount));			//	取1/16取样点
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_Medium)
	//{
	//	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), MaxAmount));			//	取1/8取样点
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_Low)
	//{
	//	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 2, 128), MaxAmount));			//	取1/4取样点
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_Auto)
	//{
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个
	//}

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
			if (Canny.Data != NULL)			std::free(Canny.Data);
			if (RowCopy != NULL)			std::free(RowCopy);
			if (PointX != NULL)				std::free(PointX);
			if (PointY != NULL)				std::free(PointY);
			if (Angle != NULL)				std::free(Angle);
			if (Status != TM_STATUS_OK)
			{
				if (Contours.PosX != NULL)		std::free(Contours.PosX);
				if (Contours.PosY != NULL)		std::free(Contours.PosY);
				if (Contours.Angle != NULL)		std::free(Contours.Angle);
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






	///////////////zhangyuantest
	//vector<cv::Point2d> ppp;
	//for (int Y = 0; Y < Contours.PointAmount; Y++)
	//{
	//	ppp.emplace_back(Contours.PosX[Y], Contours.PosY[Y]);
	//}






//FreeMemory:
	if (Canny.Data != NULL)			std::free(Canny.Data);
	if (RowCopy != NULL)			std::free(RowCopy);
	if (PointX != NULL)				std::free(PointX);
	if (PointY != NULL)				std::free(PointY);
	if (Angle != NULL)				std::free(Angle);
	if (Status != TM_STATUS_OK)
	{
		if (Contours.PosX != NULL)		std::free(Contours.PosX);
		if (Contours.PosY != NULL)		std::free(Contours.PosY);
		if (Contours.Angle != NULL)		std::free(Contours.Angle);
	}
	return Status;
}






int PMAlignTool::IM_Create_Shape_Model_Contours_none(HBitmap Template, HBitmap TemplateB, HBitmap Mask, int LowThreshold, int HighThreshold, int Optimization, int MinComponentSize, Shape_Contours &Contours, cv::Rect roi,int GranularitySize)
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
		if (Canny.Data != NULL)		std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)			std::free(PointX);
		if (PointY != NULL)			std::free(PointY);
		if (Angle != NULL)          std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	//Status = TM_Canny_zytest(TemplateB.Data, Canny.Data, Width, Height, Stride, LowThreshold, HighThreshold,3);




	//////zhangyuandebugtest
	cv::Mat srcmat(Height, Width, CV_8UC1, TemplateB.Data, Stride);
	cv::Mat cannymat(Height, Width, CV_8UC1, Canny.Data, Stride);

	cv::Canny(srcmat, cannymat, LowThreshold*5.6568, HighThreshold*5.6568, 3, true);




	if (Status != TM_STATUS_OK) {
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)	std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}


	Thiningzhangyuan(cannymat);
	//zhangyuantest:roi外的点直接置为0
	for (int r = 0; r < Height; r++) {
		for (int c = 0; c < Width; c++) {
			if (r < roi.y || r >= roi.y + roi.height ||
				c < roi.x || c >= roi.x + roi.width) {
				cannymat.at<uchar>(r, c) = 0;
			}
		}
	}





	//	清除掉小于最小组件尺寸的组件（MinComponentSize为0或1时该函数不会有什么动作的）
	//MinComponentSize = 2;
	Status = TM_ClearComponentLessThanSpecificSize(Canny.Data, Canny.Data, Width, Height, Stride, MinComponentSize);
	if (Status != TM_STATUS_OK) {
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}





	//	获取亚像素精度的坐标
	Status = TM_GetSubPixelPos(Template.Data, Canny.Data, Width, Height, Stride, PointX, PointY, Angle, Amount);
	if (Status != TM_STATUS_OK) {
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}






	////////zhangyuandebugtest
	////
	//cv::Mat contourdisplay0;
	//cv::cvtColor(cannymat, contourdisplay0, cv::COLOR_GRAY2BGR);
	//for (int i = 0; i < Amount; i++) {
	//	contourdisplay0.at<cv::Vec3b>(PointY[i], PointX[i]) = { 0,0,255 };
	//}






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
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)			std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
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
		if (Canny.Data != NULL)			std::free(Canny.Data);
		if (RowCopy != NULL)			std::free(RowCopy);
		if (PointX != NULL)				std::free(PointX);
		if (PointY != NULL)				std::free(PointY);
		if (Angle != NULL)				std::free(Angle);
		if (Status != TM_STATUS_OK)
		{
			if (Contours.PosX != NULL)		std::free(Contours.PosX);
			if (Contours.PosY != NULL)		std::free(Contours.PosY);
			if (Contours.Angle != NULL)		std::free(Contours.Angle);
		}
		return Status;
	}
	//	获取特征点的位置和在原图中的梯度角度信息
	{
		unsigned char *First = RowCopy;
		unsigned char *Second = RowCopy + (Width + 2);
		unsigned char *Third = RowCopy + (Width + 2) * 2;

		std::memcpy(Second, Template.Data, 1);
		std::memcpy(Second + 1, Template.Data, Width);												//	拷贝数据到中间位置
		std::memcpy(Second + (Width + 1), Template.Data + (Width - 1), 1);
		std::memcpy(First, Second, (Width + 2));														//	第一行和第二行一样
		std::memcpy(Third, Template.Data + Stride, 1);												//	拷贝第二行数据
		std::memcpy(Third + 1, Template.Data + Stride, Width);
		std::memcpy(Third + (Width + 1), Template.Data + Stride + (Width - 1), 1);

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
				std::memcpy(Third, Second, (Width + 2));
			}
			else
			{
				std::memcpy(Third, Template.Data + (Y + 1) * Stride, 1);
				std::memcpy(Third + 1, Template.Data + (Y + 1) * Stride, Width);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				std::memcpy(Third + (Width + 1), Template.Data + (Y + 1) * Stride + (Width - 1), 1);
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
						Contours.PosX[Index] = PointX[Pos];		// +0.5f	//	X
						Contours.PosY[Index] = PointY[Pos];		//	Y
																	//	使用的Opencv的快速版本fastatan2函数，返回的角度范围是[0,360]度,无论是基于夹角余弦的还是基于归一化梯度的，都可以借用这个角度
						Contours.Angle[Index] = TM_Atan2((float)DeriY, (float)DeriX);// Angle[Pos];			// TM_Atan2(DeriY, DeriX);	
						Index++;
					}
					Pos++;
				}
			}
		}
	}




	////
	//cv::Mat contourdisplay;
	//cv::cvtColor(cannymat, contourdisplay,cv::COLOR_GRAY2BGR);
	//for (int i = 0; i < Contours.PointAmount;i++) {
	//	contourdisplay.at<cv::Vec3b>(Contours.PosY[i], Contours.PosX[i]) = {0,0,255};
	//}


	//zhangyuantest:再筛选一次，去除所有原始roi外的点
	for (int i = 0; i < Contours.PointAmount; i++) {
		Contours.PosX[i] -= roi.x;
		Contours.PosY[i] -= roi.y;
		//
		Contours.Height = roi.height;
		Contours.Width = roi.width;

	}






	//	防止溢出，以及减少数据计算量
	int MaxAmount = Contours.PointAmount, PointAmount = Contours.PointAmount;



	//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> Optimization, 128), MaxAmount));

	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个



	//if (Optimization == TM_Optimization_Point_Reduction_None)			//	全部保留
	//{
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_High)
	//{
	//	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 8, 128), MaxAmount));			//	取1/16取样点
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_Medium)
	//{
	//	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 3, 128), MaxAmount));			//	取1/8取样点
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_Low)
	//{
	//	TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 2, 128), MaxAmount));			//	取1/4取样点
	//}
	//else if (Optimization == TM_Optimization_Point_Reduction_Auto)
	//{
		//TM_Shape_SelectScatteredFeatures_Linemod(Contours.PosX, Contours.PosY, Contours.Angle, PointAmount, TM_Min(TM_Max(Contours.PointAmount >> 0, 128), MaxAmount));					//	取1/8取样点,同时最大数量不大于1024个
	//}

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
			if (Canny.Data != NULL)			std::free(Canny.Data);
			if (RowCopy != NULL)			std::free(RowCopy);
			if (PointX != NULL)				std::free(PointX);
			if (PointY != NULL)				std::free(PointY);
			if (Angle != NULL)				std::free(Angle);
			if (Status != TM_STATUS_OK)
			{
				if (Contours.PosX != NULL)		std::free(Contours.PosX);
				if (Contours.PosY != NULL)		std::free(Contours.PosY);
				if (Contours.Angle != NULL)		std::free(Contours.Angle);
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






	///////////////zhangyuantest
	//vector<cv::Point2d> ppp;
	//for (int Y = 0; Y < Contours.PointAmount; Y++)
	//{
	//	ppp.emplace_back(Contours.PosX[Y], Contours.PosY[Y]);
	//}






//FreeMemory:
	if (Canny.Data != NULL)			std::free(Canny.Data);
	if (RowCopy != NULL)			std::free(RowCopy);
	if (PointX != NULL)				std::free(PointX);
	if (PointY != NULL)				std::free(PointY);
	if (Angle != NULL)				std::free(Angle);
	if (Status != TM_STATUS_OK)
	{
		if (Contours.PosX != NULL)		std::free(Contours.PosX);
		if (Contours.PosY != NULL)		std::free(Contours.PosY);
		if (Contours.Angle != NULL)		std::free(Contours.Angle);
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
				//	保存向量的坐标和角度
				Angle[Index] = TM_Atan2(Nx, -Ny);		//	这里的Nx,Ny源代码是写反了的		vector2angle(ny, nx);
				PointX[Index] = (float)X_ ;
				PointY[Index] = (float)Y_ ;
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
	//	OSTU二值化数据
	int Histgram[65536] = { 0 };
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


	//int Sep[14] = { 0, 8, 16, 32, 64, 128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768 };
	//const int MinLen = 8;


	//int Sep[14] = { 0, 64,  128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768,60000,10000000 };
	//const int MinLen = 64;


	int Sep[14] = { 0, 64,  128, 256, 512, 1024, 2048, 4096, 8192, 16384, 32768,60000,10000000 };
	const int MinLen = 64;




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




int PMAlignTool::TM_GetPyramidRect(cv::Rect roi_comparetodilate, int Level, cv::Rect & recttemp) {
	for (int Y = 0; Y < Level; Y++)
	{
		int HBitmapW, HBitmapH;
		TM_GetPyramidSize(roi_comparetodilate.width, roi_comparetodilate.height, Y, HBitmapW, HBitmapH);                                //        分配各级及高斯金字塔的内存空间
		//
		recttemp.x = roi_comparetodilate.x / 2.0;
		recttemp.y = roi_comparetodilate.y / 2.0;
		recttemp.width = HBitmapW;
		recttemp.height = HBitmapH;

	}
	return TM_STATUS_OK;
}
