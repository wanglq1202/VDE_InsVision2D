#include"pch.h"
#include"PMAlignTool.h"


PMAlignTool::PMAlignTool() {
	this->ModelID = 0;
	//trainparameters
	this->NumLevels_train = 0;
	this->AngleStart_train = 0;
	this->AngleExtent_train = 0;
	this->AngleStep_train = 0;
	this->ScaleMin_train = 0;
	this->ScaleMax_train = 0;
	this->ScaleStep_train = 0.1;
	this->Optimization_train = 0;
	this->Metric_train = 0;
	this->LowThreshold_train = 0;
	this->HighThreshold_train = 0;
	this->MinContrast_train = 0;
	this->MinComponentSize_train = 0;
	this->Pregeneration_train = 0;
	//
	this->ScaleCMin_train = 0;
	this->ScaleCMax_train = 0;
	this->ScaleCStep_train = 0.1;
	//runparameters
	this->AngleStart_run = 0;
	this->AngleExtent_run = 0;
	this->ScaleMin_run = 0;
	this->ScaleMax_run = 0;
	this->MinScore_run = 0;
	this->NumMatches_run = 0;
	this->MaxOverlap_run = 0;
	this->SubPixel_run = 0;
	this->NumLevels_run = 0;
	this->Greediness_run = 0;
	//
	this->ScaleCMin_run = 0;
	this->ScaleCMax_run = 0;
	//
	this->isrunning = 0;
	this->istraining = 0;
}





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



void PMAlignTool::setparameters_run(PMAlignToolParameters_run params) {
	//runparameters
	this->AngleStart_run = params.AngleStart_run;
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
}




void PMAlignTool::Clear_Shape_Model()
{
	if (this->isrunning == 1) {
		return;
	}
	if (this->ModelID != 0)
	{
		int Flag = ((int *)this->ModelID)[0];
		//	Shape_Model		Scaled_Shape_Model		Aniso_Shape_Model
		if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
		{
			Shape_Model *NM = (Shape_Model *)this->ModelID;
			//	节点数据
			if (NM->Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
			{
				for (int Y = 0; Y < 3; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
				{
					if (NM->Node[Y].Angle != NULL)	std::free(NM->Node[Y].Angle);
					//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
					if (NM->Node[Y].ScaleR != NULL)	std::free(NM->Node[Y].ScaleR);
					if (NM->Node[Y].ScaleC != NULL)	std::free(NM->Node[Y].ScaleC);
					if (NM->Node[Y].NSRT != NULL)
					{
						if (NM->Pregeneration != 0)						//	预生成部分的数据
						{
							int Amount = 0;
							if (Flag == 20230101)						//	Shape_Model
								Amount = NM->Node[Y].AngleAmount;
							else if (Flag == 20230202)					//	Scaled_Shape_Model
								Amount = NM->Node[Y].AngleAmount * NM->Node[Y].ScaleRAmount;
							else if (Flag == 20230303)					//	Aniso_Shape_Model
								Amount = NM->Node[Y].AngleAmount * NM->Node[Y].ScaleRAmount * NM->Node[Y].ScaleCAmount;
							for (int X = 0; X < Amount; X++)
							{
								if (NM->Node[Y].NSRT[X].PosX != NULL)		std::free(NM->Node[Y].NSRT[X].PosX);
								if (NM->Node[Y].NSRT[X].PosY != NULL)		std::free(NM->Node[Y].NSRT[X].PosY);
								if (NM->Node[Y].NSRT[X].GradientX != NULL)	std::free(NM->Node[Y].NSRT[X].GradientX);
								if (NM->Node[Y].NSRT[X].GradientY != NULL)	std::free(NM->Node[Y].NSRT[X].GradientY);
							}
						}
						std::free(NM->Node[Y].NSRT);
					}
				}
				std::free(NM->Node);
			}
			//	轮廓数据
			if (NM->Contours != NULL)
			{
				for (int Y = 0; Y < 3; Y++)
				{
					if (NM->Contours[Y].PosX != NULL)	std::free(NM->Contours[Y].PosX);
					if (NM->Contours[Y].PosY != NULL)	std::free(NM->Contours[Y].PosY);
					if (NM->Contours[Y].Angle != NULL)	std::free(NM->Contours[Y].Angle);
				}
				std::free(NM->Contours);
			}
			//	注意把这些数据全部清0
			memset(NM, 0, sizeof(Shape_Model));
			std::free((void *)this->ModelID);
			this->ModelID = 0;
		}
	}
}




//0:shapemodel 1:scaleshapemodel 2:anisoshapemodel
void PMAlignTool::Clear_Shape_Model(Shape_Model*& NM__, int modeltype,int NMSize)

{
	int Flag;
	if (modeltype == 0) {
		Flag = 20230101;
	}
	else if (modeltype == 1) {
		Flag = 20230202;
	}
	else if (modeltype == 2) {
		Flag = 20230303;
	}
	else {
		return;
	}
	//节点数据
	if (NM__->Node != NULL)				//	注意只要他下面还有子指针，就要先判断母指针是否为空，否则就会出错
	{
		for (int Y = 0; Y < NMSize; Y++)		//	用Reserved变量保存了真正的分配内存时使用的金字塔层数
		{
			if (NM__->Node[Y].Angle != NULL)	std::free(NM__->Node[Y].Angle);
			//	要做判断，因为在Shape_Model和Scaled_Shape_Model时下面两个有可能没有分配数据
			if (NM__->Node[Y].ScaleR != NULL)	std::free(NM__->Node[Y].ScaleR);
			if (NM__->Node[Y].ScaleC != NULL)	std::free(NM__->Node[Y].ScaleC);
			if (NM__->Node[Y].NSRT != NULL)
			{
				if (NM__->Pregeneration != 0)						//	预生成部分的数据
				{
					int Amount = 0;
					if (Flag == 20230101)						//	Shape_Model
						Amount = NM__->Node[Y].AngleAmount;
					else if (Flag == 20230202)					//	Scaled_Shape_Model
						Amount = NM__->Node[Y].AngleAmount * NM__->Node[Y].ScaleRAmount;
					else if (Flag == 20230303)					//	Aniso_Shape_Model
						Amount = NM__->Node[Y].AngleAmount * NM__->Node[Y].ScaleRAmount * NM__->Node[Y].ScaleCAmount;
					for (int X = 0; X < Amount; X++)
					{
						if (NM__->Node[Y].NSRT[X].PosX != NULL)		std::free(NM__->Node[Y].NSRT[X].PosX);
						if (NM__->Node[Y].NSRT[X].PosY != NULL)		std::free(NM__->Node[Y].NSRT[X].PosY);
						if (NM__->Node[Y].NSRT[X].GradientX != NULL)	std::free(NM__->Node[Y].NSRT[X].GradientX);
						if (NM__->Node[Y].NSRT[X].GradientY != NULL)	std::free(NM__->Node[Y].NSRT[X].GradientY);
					}
				}
				std::free(NM__->Node[Y].NSRT);
			}
		}
		std::free(NM__->Node);
	}
	//	轮廓数据
	if (NM__->Contours != NULL)
	{
		for (int Y = 0; Y < NMSize; Y++)
		{
			if (NM__->Contours[Y].PosX != NULL)	std::free(NM__->Contours[Y].PosX);
			if (NM__->Contours[Y].PosY != NULL)	std::free(NM__->Contours[Y].PosY);
			if (NM__->Contours[Y].Angle != NULL)	std::free(NM__->Contours[Y].Angle);
		}
		std::free(NM__->Contours);
	}
	//	注意把这些数据全部清0
	memset(NM__, 0, sizeof(Shape_Model));

	//
	return;
}










int  PMAlignTool::Get_Shape_Model_Contours(Shape_Contours &Contours, int Level)
{
	if (this->ModelID == 0)				return TM_STATUS_INVALIDPARAMETER;
	int Flag = ((int *)this->ModelID)[0];
	if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
	{
		////【原始金字塔版本】
		//Shape_Model *SM = (Shape_Model *)this->ModelID;
		//if (Level >= SM->NumLevels) {
		//	return TM_STATUS_INVALIDPARAMETER;
		//}
		//Contours = SM->Contours[Level];
		//return TM_STATUS_OK;




		//////【新版本：返回粗糙/精细/全部特征】
		int matchindex =2;
		Shape_Model *SM = (Shape_Model *)this->ModelID;
		//
		Contours.Width = SM->Contours[matchindex].Width;
		Contours.Height = SM->Contours[matchindex].Height;
		Contours.PointAmount = SM->Contours[matchindex].PointAmount;
		Contours.Rect = SM->Contours[matchindex].Rect;
		Contours.Reserved = SM->Contours[matchindex].Reserved;
		// 为指针分配新内存，并复制数据
		if (Contours.PointAmount > 0) {
			Contours.PosX = new float[Contours.PointAmount];
			Contours.PosY = new float[Contours.PointAmount];
			Contours.Angle = new float[Contours.PointAmount];
			// 复制数组内容
			std::memcpy(Contours.PosX, SM->Contours[matchindex].PosX, Contours.PointAmount * sizeof(float));
			std::memcpy(Contours.PosY, SM->Contours[matchindex].PosY, Contours.PointAmount * sizeof(float));
			std::memcpy(Contours.Angle, SM->Contours[matchindex].Angle, Contours.PointAmount * sizeof(float));
		}
		//
		for (int i = 0; i < Contours.PointAmount;i++) {

			Contours.PosX[i] += 0.5;
			Contours.PosY[i] += 0.5;

			Contours.PosX[i] *= this->GranularityTrain[matchindex];
			Contours.PosY[i] *= this->GranularityTrain[matchindex];


		}





	}
	return TM_STATUS_INVALIDPARAMETER;
}






int  PMAlignTool::Get_Shape_Model_Params(int *NumLevels, float *AngleStart, float *AngleExtent, float *AngleStep, float *ScaleMin, float *ScaleMax, float *ScaleStep, int *LowThreshold, int *HighThreshold, int *Metric, int *MinContrast)
{
	if (this->ModelID != 0)
	{
		int Flag = ((int *)this->ModelID)[0];
		if ((Flag == 20230101) || (Flag == 20230202) || (Flag == 20230303))
		{
			Shape_Model *SM = (Shape_Model *)this->ModelID;
			*NumLevels = SM->NumLevels;
			*AngleStart = SM->AngleStart;
			*AngleExtent = SM->AngleExtent;
			*AngleStep = SM->AngleStep;
			*(ScaleMin + 0) = SM->ScaleRMin;
			*(ScaleMin + 1) = SM->ScaleCMin;
			*(ScaleMax + 0) = SM->ScaleRMax;
			*(ScaleMax + 1) = SM->ScaleCMax;
			*(ScaleStep + 0) = SM->ScaleRStep;
			*(ScaleStep + 1) = SM->ScaleCStep;
			*LowThreshold = SM->LowThreshold;
			*HighThreshold = SM->HighThreshold;
			*Metric = SM->Metric;
			*MinContrast = SM->MinContrast;
			return TM_STATUS_OK;
		}
	}
	return TM_STATUS_INVALIDPARAMETER;
}




//
//int PMAlignTool::Create_Shape_Model(HBitmap *Template, HBitmap *Mask, int &NumLevelsOut)
//{
//	if (this->isrunning==1) {
//		return TM_STATUS_IsRunning;
//	}
//	//防冲突标志位
//	this->istraining = 1;
//
//
//	NumLevelsOut = this->NumLevels_train;
//
//
//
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
//	if ((this->Optimization_train < 0) || (Optimization_train > 4)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((Metric_train < 0) || (Metric_train > 1)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((Pregeneration_train < 0) || (Pregeneration_train > 1)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//
//	if (AngleStep_train < 0)			AngleStep_train = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
//	if (AngleStep_train > 11.25f)		AngleStep_train = 11.25f;
//	if (AngleExtent_train >= 360)		AngleExtent_train = 360;									//	
//
//	bool HasMask = (Mask != NULL);
//
//	int AutoThreshold = 0;
//	if ((LowThreshold_train == 0) || (HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
//	{
//		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
//	}
//	if (HighThreshold_train == 0)			HighThreshold_train = AutoThreshold;
//	if (LowThreshold_train == 0)			LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
//	if (MinContrast_train == 0)			MinContrast_train = HighThreshold_train / 4;
//	MinContrast_train = TM_Max(MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
//
//	LowThreshold_train = TM_ClampI(LowThreshold_train, 4, 200);
//	HighThreshold_train = TM_ClampI(HighThreshold_train, 4, 200);
//	MinContrast_train = TM_ClampI(MinContrast_train, 0, 100);
//	if (LowThreshold_train > HighThreshold_train)		HighThreshold_train = LowThreshold_train;
//	if (MinContrast_train > LowThreshold_train)			MinContrast_train = LowThreshold_train;			//	最小对比度不能比低阈值还小
//
//	int AutoLevel = TM_GetAutoPyramidLevelS(*Template);						//	这里仅仅是从尺寸上去计算，实际上应该结合找到的特征点的位置来处理，在后面的代码里有修改
//	if (NumLevelsOut > AutoLevel) NumLevelsOut = AutoLevel + 1;							//	最大只能是自动层数+1
//	if (NumLevelsOut == 0) NumLevelsOut = AutoLevel;										//	如果设置为0，则使用自动层数
//	if (AngleStep_train == 0)	AngleStep_train = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
//
//	ModelID = 0;						//	也要先将其初始化为0值，否则一旦ID分配失败，后续的释放也可能有问题（ID不为0，TM_Clear_Model会执行错误的free指令）
//	HBitmap *PyramidT = NULL;			//	必须在前面将其声明而且要初始化为NULL，否则，如果在分配PyramidT之前就执行了FreeMemory，会导致这个变量不存在
//	HBitmap *PyramidB = NULL;			//	我们的特征点需要从稍作去噪的图中获取，与其每次都旋转未去噪的图，不如在根源上去噪。
//	HBitmap *PyramidM = NULL;			//	蒙版的金字塔信息
//	HBitmap TemplateB;					//	保存模板图像的去噪结果
//	TemplateB.Data = NULL;
//
//	Shape_Model *SM = (Shape_Model *)calloc(1, sizeof(Shape_Model));
//	if (SM == NULL) { 
//		Status = TM_STATUS_OUTOFMEMORY;	
//	    //
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true) {
//				TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			}
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL) {
//			free(TemplateB.Data);
//		}
//		//
//		this->istraining = 0;
//		return Status;
//	}
//	ModelID = (IntPtr)(SM);
//
//	TM_CorrectAngle(AngleStart_train, AngleExtent_train, AngleStep_train);							//	校正角度参数
//
//	SM->Flag = 20230101;
//	SM->NumLevels = SM->Reserved = NumLevelsOut;				//	由于后续可能修改NumLevels的值，而为了避免重新分配内存，这里用Reserved保存临时的值
//	SM->AutoLevels = AutoLevel;
//	SM->AngleStart = AngleStart_train;
//	SM->AngleExtent = AngleExtent_train;
//	SM->AngleStep = AngleStep_train;
//	SM->ScaleRMin = 1.0f;									//	这些参数对本函数其实是没有作用的
//	SM->ScaleRMax = 1.0f;
//	SM->ScaleRStep = 0.0f;
//	SM->ScaleCMin = 1.0f;
//	SM->ScaleCMax = 1.0f;
//	SM->ScaleCStep = 0.0f;
//	SM->Width = Template->Width;
//	SM->Height = Template->Height;
//	SM->LowThreshold = LowThreshold_train;
//	SM->HighThreshold = HighThreshold_train;
//	SM->MinContrast = MinContrast_train;
//	SM->Metric = Metric_train;
//	SM->MinComponentSize = MinComponentSize_train;
//	SM->Pregeneration = Pregeneration_train;
//	// SM->Reserved = -1;
//
//	SM->Node = (Shape_Node *)calloc(SM->NumLevels, sizeof(Shape_Node));				//	注意这种下面还有指针的结构一定要进行初始化，最简单的就是使用calloc函数
//	SM->Contours = (Shape_Contours *)calloc(SM->NumLevels, sizeof(Shape_Contours));			//	注意这种下面还有指针的结构一定要进行初始化，最简单的就是使用calloc函数
//	PyramidT = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	PyramidB = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	PyramidM = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	
//	
//	if (SM->Node == NULL ||
//		SM->Contours == NULL ||
//		PyramidT == NULL ||
//		PyramidB == NULL ||
//		PyramidM == NULL) {
//		Status = TM_STATUS_OUTOFMEMORY;	
//		//
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true) {
//				TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			}
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL) {
//			free(TemplateB.Data);
//		}
//		//
//		this->istraining = 0;
//		return Status;
//	}
//	//
//	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
//	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
//	if (TemplateB.Data == NULL) { 
//		Status = TM_STATUS_OUTOFMEMORY; 
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true) {
//				TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			}
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL) {
//			free(TemplateB.Data);
//		}
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	Status = TM_GaussBlur(Template->Data, TemplateB.Data, Template->Width, Template->Height, Template->Stride, 1.0f);	//	对模板进行去噪
//	if (Status != TM_STATUS_OK) {
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true) {
//				TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			}
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL) {
//			free(TemplateB.Data);
//		}
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	Status = TM_CreateGaussPyramid(*Template, PyramidT, NumLevelsOut, false);		//	模板图的各层高斯金字塔数据
//	if (Status != TM_STATUS_OK) {
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true) {
//				TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			}
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL) {
//			free(TemplateB.Data);
//		}
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	Status = TM_CreateGaussPyramid(TemplateB, PyramidB, NumLevelsOut, false);		//	模糊后的模板图的各层高斯金字塔数据
//	if (Status != TM_STATUS_OK) {
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true) {
//				TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			}
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL) {
//			free(TemplateB.Data);
//		}
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	if (HasMask == true)
//	{
//		Status = TM_CreateGaussPyramid(*Mask, PyramidM, NumLevelsOut, false);		//	模糊后的模板图的各层高斯金字塔数据
//		if (Status != TM_STATUS_OK) {
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true) {
//					TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				}
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL) {
//				free(TemplateB.Data);
//			}
//			//
//			this->istraining = 0;
//			return Status;
//		}
//		for (int Y = 0; Y < NumLevelsOut; Y++)
//		{
//			Status = TM_Threshold(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride, 127);			//	高斯金字塔是个平滑的过程，必然会产生非黑白的像素，因此这里大于127，就设置为白色了，看是否有必要了
//			if (Status != TM_STATUS_OK) {
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true) {
//						TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					}
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL) {
//					free(TemplateB.Data);
//				}
//				//
//				this->istraining = 0;
//				return Status;
//			}
//			Status = TM_Dilate_3x3(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride);		//	边缘还要稍微做点扩展,即白色区域稍微增大一点
//			if (Status != TM_STATUS_OK) {
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true) {
//						TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					}
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL) {
//					free(TemplateB.Data);
//				}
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
//	int AngleAmount = (int)(SM->AngleExtent / SM->AngleStep) + 1;						//	要不要+1呢
//	for (int Y = 0; Y < NumLevelsOut; Y++)
//	{
//		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
//		//int NewContrast = TM_Min((int)(Contrast * powf(1.02f, (float)Y)), 255);
//		int NewLowContrast = TM_Max((int)(LowThreshold_train * powf(0.95f, (float)Y)), 5);
//		int NewHighContrast = TM_Max((int)(HighThreshold_train * powf(0.95f, (float)Y)), 5);
//		SM->Node[Y].Width = PyramidT[Y].Width;
//		SM->Node[Y].Height = PyramidT[Y].Height;
//		SM->Node[Y].AngleAmount = AngleAmount;
//		SM->Node[Y].ScaleRAmount = 1;
//		SM->Node[Y].ScaleCAmount = 1;
//		SM->Node[Y].ScaleR = NULL;														//	赋值为空指针
//		SM->Node[Y].ScaleC = NULL;
//		SM->Node[Y].Reserved = -1;
//		//	使用共同的创建轮廓的函数
//		Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, Optimization_train, MinComponentSize_train >> Y, SM->Contours[Y]);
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
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true) {
//						TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					}
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL) {
//					free(TemplateB.Data);
//				}
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//		if (Status != TM_STATUS_OK) {
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true) {
//					TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				}
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL) {
//				free(TemplateB.Data);
//			}
//			//
//			this->istraining = 0;
//			return Status;
//		}
//
//
//		SM->Node[Y].Angle = (float *)calloc(SM->Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
//		if (SM->Node[Y].Angle == NULL) { 
//			Status = TM_STATUS_OUTOFMEMORY;	
//		    //
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true) {
//					TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				}
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL) {
//				free(TemplateB.Data);
//			}
//			//
//			this->istraining = 0;
//			return Status;
//		}
//
//		//	按照如下的方式进行角度的取样
//		//	0	1	2	3	4	5	6	7	8	9	10	11	12	13	14	15	16		最底层17个元素
//		//	0		2		4		6		8		19		12		14		16		第二层9个元素
//		//	0				4				8				12				16		第三层5个元素
//		//	0								8								16		第四层3个元素
//		//	0																16		第五层2个元素
//		//	0																		第六层1个元素
//		if (Y == 0)
//		{
//			for (int X = 0; X < AngleAmount; X++)
//			{
//				SM->Node[Y].Angle[X] = SM->AngleStart + X * SM->AngleStep;				//	最顶层的角度，按AngleStep进行量化
//			}
//		}
//		else
//		{
//			for (int X = 0; X < AngleAmount; X++)
//			{
//				SM->Node[Y].Angle[X] = SM->Node[Y - 1].Angle[X * 2];					//	事实证明还是这样的结果最稳定，曾尝试当上一层角度数量为偶数时，求平均值，为奇数时，取整值，结果不好
//			}
//		}
//
//		//	如果不预生成数据，从理论上说我们是不需要分配这个部分的内存的，但是为了后续的方便，我们在创建时分配他
//		//	这样我们可以用这个结构里的除了那几个指针之外的其他的数据（比如在合适的地方填充，然后可以后续调用）
//		SM->Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(SM->Node[Y].AngleAmount, sizeof(Shape_RotatedTemplate));
//		if (SM->Node[Y].NSRT == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;	
//		    //
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true) {
//					TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				}
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL) {
//				free(TemplateB.Data);
//			}
//			//
//			this->istraining = 0;
//			return Status;
//		}
//
//		//	预生成数据
//		if (Pregeneration_train != 0)
//		{
//			//#pragma omp parallel for
//			for (int X = 0; X < AngleAmount; X++)
//			{
//				//	不带缩放的版本，ScaleR和ScaleC都是设置1.0f,同时还是要考虑重复的特征点要删除的，然后这个本身就是较慢的过程，所以在加上一个重新分配内存的过程也无所谓
//				int StatusOmp = TM_GetRotateImageInfo_WithBaseInfo(SM->Contours[Y], SM->Node[Y].Angle[X], 1.0f, 1.0f, true, true, SM->Node[Y].NSRT[X]);
//				Status += StatusOmp;		//	omp语句里不容许goto语法，因此，我用状态的返回值相加，也可以判断计算过程是否有失败的
//			}
//			if (Status != TM_STATUS_OK) {
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true) {
//						TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					}
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL) {
//					free(TemplateB.Data);
//				}
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//		else
//		{
//			//	Do nothing
//		}
//		AngleAmount = (AngleAmount + 1) >> 1;			//	下一层的角度寻找的角度数量要减一半， +1这样就不会出现角度数量为0的情况了，
//	}
////FreeMemory:
//	if (Status != TM_STATUS_OK) {
//		this->Clear_Shape_Model();
//	}
//	if (PyramidT != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//		free(PyramidT);
//	}
//	if (PyramidB != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//		free(PyramidB);
//	}
//	if (PyramidM != NULL)			//	这个无论如何都是要释放的
//	{
//		if (HasMask == true) { 
//			TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false); 
//		}
//		free(PyramidM);
//	}
//	if (TemplateB.Data != NULL) {
//		free(TemplateB.Data);
//	}
//	//
//	this->istraining = 0;
//	return Status;
//}
//
//
//
//
//int PMAlignTool::Create_Aniso_Shape_Model(HBitmap *Template, HBitmap *Mask, int &NumLevelsOut)
//{
//	if (this->isrunning == 1) {
//		return TM_STATUS_IsRunning;
//	}
//	//防冲突标志位
//	this->istraining = 1;
//
//
//
//	NumLevelsOut = this->NumLevels_train;
//
//
//	int Status = TM_STATUS_OK;
//	if (Template->Stride / Template->Width != 1) { 
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER; 
//	}
//	if ((NumLevelsOut < 0) || (NumLevelsOut > 15)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if (AngleExtent_train < 0) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((Optimization_train < 0) || (Optimization_train > 4)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((Metric_train < 0) || (Metric_train > 1)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//	if ((Pregeneration_train < 0) || (Pregeneration_train > 1)) {
//		this->istraining = 0;
//		return TM_STATUS_INVALIDPARAMETER;
//	}
//
//	if (AngleStep_train < 0)			AngleStep_train = 0;										//	Restriction: (AngleStep >= 0) && (AngleStep <= (pi / 16))
//	if (AngleStep_train > 11.25f)		AngleStep_train = 11.25f;
//	if (AngleExtent_train >= 360)		AngleExtent_train = 360;									//	
//	if (ScaleMin_train < 0)			ScaleMin_train = 0;
//	if (ScaleMax_train > 10)			ScaleMax_train = 10;
//	if (ScaleMax_train < ScaleMin_train)	ScaleMax_train = ScaleMin_train;
//	if (ScaleStep_train < 0)			ScaleStep_train = 0.0f;
//	if (ScaleCMin_train < 0)			ScaleCMin_train = 0;
//	if (ScaleCMax_train > 10)			ScaleCMax_train = 10;
//	if (ScaleCMax_train < ScaleCMin_train)	ScaleCMax_train = ScaleCMin_train;
//	if (ScaleCStep_train < 0)			ScaleCStep_train = 0.0f;
//
//	bool HasMask = (Mask != NULL);
//
//	int AutoThreshold = 0;
//	if ((LowThreshold_train == 0) || (HighThreshold_train == 0))					//	两个参数中有一个为0，则计算出自动阈值（这个自动阈值是指的高阈值）
//	{
//		TM_GetAutoContrast(*Template, AutoThreshold);					//	早期的版本采用里的原始图像的OSTU作为自动对比度的值，但是那个对很多模板图会出现问题，导致没有特征点这里改用Canny检测时的非极大值抑制图像的OSTU结果作为参数就比较合适了
//	}
//	if (HighThreshold_train == 0)			HighThreshold_train = AutoThreshold;
//	if (LowThreshold_train == 0)			LowThreshold_train = AutoThreshold / 2;	//	大部分文献都把低阈值取为高阈值的一半
//	if (MinContrast_train == 0)			MinContrast_train = HighThreshold_train / 4;
//	MinContrast_train = TM_Max(MinContrast_train, 1);								//	最小值取1，避免后续的TM_Edge_Sobel_Src计算除以0
//
//	LowThreshold_train = TM_ClampI(LowThreshold_train, 4, 200);
//	HighThreshold_train = TM_ClampI(HighThreshold_train, 4, 200);
//	MinContrast_train = TM_ClampI(MinContrast_train, 0, 100);
//	if (LowThreshold_train > HighThreshold_train)		HighThreshold_train = LowThreshold_train;
//	if (MinContrast_train > LowThreshold_train)			MinContrast_train = LowThreshold_train;			//	最小对比度不能比低阈值还小
//
//	int AutoLevel = TM_GetAutoPyramidLevelS(*Template);
//	if (NumLevelsOut > AutoLevel)
//		NumLevelsOut = AutoLevel + 1;									//	最大只能是自动层数+1
//	if (NumLevelsOut == 0)
//		NumLevelsOut = AutoLevel;										//	如果设置为0，则使用自动层数
//	if (AngleStep_train == 0)
//		AngleStep_train = TM_GetAutoAngleStep(*Template) * 180 / TM_PI;	//	转换为角度
//
//	ModelID = 0;						//	也要先将其初始化为0值，否则一旦ID分配失败，后续的释放也可能有问题（ID不为0，TM_Clear_Model会执行错误的free指令）
//	HBitmap *PyramidT = NULL;			//	必须在前面将其声明而且要初始化为NULL，否则，如果在分配PyramidT之前就执行了FreeMemory，会导致这个变量不存在
//	HBitmap *PyramidB = NULL;			//	我们的特征点需要从稍作去噪的图中获取，与其每次都旋转未去噪的图，不如在根源上去噪。
//	HBitmap *PyramidM = NULL;			//	蒙版的金字塔信息
//	HBitmap TemplateB;					//	保存模板图像的去噪结果
//	TemplateB.Data = NULL;
//
//	unsigned char *ID = (unsigned char *)calloc(1, sizeof(Shape_Model));
//	if (ID == NULL) { 
//		Status = TM_STATUS_OUTOFMEMORY;	
//	   //
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	Shape_Model *SM = (Shape_Model *)ID;
//	ModelID = (IntPtr)(ID);
//
//	memset(SM, 0, sizeof(Shape_Model));
//
//	TM_CorrectAngle(AngleStart_train, AngleExtent_train, AngleStep_train);							//	校正角度参数
//	SM->Flag = 20230303;
//	SM->NumLevels = SM->Reserved = NumLevelsOut;
//	SM->AutoLevels = AutoLevel;
//	SM->AngleStart = AngleStart_train;
//	SM->AngleExtent = AngleExtent_train;
//	SM->AngleStep = AngleStep_train;
//	SM->Width = Template->Width;
//	SM->Height = Template->Height;
//	SM->LowThreshold = LowThreshold_train;
//	SM->HighThreshold = HighThreshold_train;
//	SM->MinContrast = MinContrast_train;
//	SM->Metric = Metric_train;
//	SM->MinComponentSize = MinComponentSize_train;
//	SM->Pregeneration = Pregeneration_train;
//	// SM->Reserved = -1;
//
//	SM->Node = (Shape_Node *)calloc(SM->NumLevels, sizeof(Shape_Node));			//	注意这种下面还有指针的结构一定要进行初始化，最简单的就是使用calloc函数
//	SM->Contours = (Shape_Contours *)calloc(SM->NumLevels, sizeof(Shape_Contours));					//	注意这种下面还有指针的结构一定要进行初始化，最简单的就是使用calloc函数
//	PyramidT = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	PyramidB = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	PyramidM = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));
//	
//	//
//	
//	if (SM->Node == NULL||
//		SM->Contours == NULL||
//		PyramidT == NULL ||
//		PyramidB == NULL ||
//		PyramidM == NULL) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	TemplateB.Width = Template->Width, TemplateB.Height = Template->Height, TemplateB.Stride = Template->Stride;
//	TemplateB.Data = (unsigned char *)malloc(TemplateB.Height * TemplateB.Stride);
//	if (TemplateB.Data == NULL) {
//		Status = TM_STATUS_OUTOFMEMORY;
//		//
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	Status = TM_GaussBlur(Template->Data, TemplateB.Data, Template->Width, Template->Height, Template->Stride, 1.0f);	//	对模板进行去噪
//	if (Status != TM_STATUS_OK) {
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//	Status = TM_CreateGaussPyramid(*Template, PyramidT, NumLevelsOut, false);							//	模板图的各层高斯金字塔数据
//	if (Status != TM_STATUS_OK) {
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//
//	Status = TM_CreateGaussPyramid(TemplateB, PyramidB, NumLevelsOut, false);							//	模糊后的模板图的各层高斯金字塔数据
//	if (Status != TM_STATUS_OK) {
//		if (Status != TM_STATUS_OK) {
//			this->Clear_Shape_Model();
//		}
//		if (PyramidT != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//			free(PyramidT);
//		}
//		if (PyramidB != NULL)			//	这个无论如何都是要释放的
//		{
//			TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//			free(PyramidB);
//		}
//		if (PyramidM != NULL)			//	这个无论如何都是要释放的
//		{
//			if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//			free(PyramidM);
//		}
//		if (TemplateB.Data != NULL)	free(TemplateB.Data);
//		//
//		this->istraining = 0;
//		return Status;
//	}
//
//
//	if (HasMask == true)
//	{
//		Status = TM_CreateGaussPyramid(*Mask, PyramidM, NumLevelsOut, false);							//	模糊后的模板图的各层高斯金字塔数据
//		if (Status != TM_STATUS_OK) {
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//
//
//		for (int Y = 0; Y < NumLevelsOut; Y++)
//		{
//			Status = TM_Threshold(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride, 127);		//	大于0，就设置为白色了
//			if (Status != TM_STATUS_OK) {
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//
//			Status = TM_Dilate_3x3(PyramidM[Y].Data, PyramidM[Y].Data, PyramidM[Y].Width, PyramidM[Y].Height, PyramidM[Y].Stride);	//	边缘还要稍微做点扩展
//			if (Status != TM_STATUS_OK) {
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//
//		}
//	}
//	else
//	{
//		memset(PyramidM, 0, NumLevelsOut * sizeof(HBitmap));
//	}
//	SM->ScaleRMin = ScaleMin_train;
//	SM->ScaleRMax = ScaleMax_train;
//	SM->ScaleRStep = ScaleStep_train;
//	SM->ScaleCMin = ScaleCMin_train;
//	SM->ScaleCMax = ScaleCMax_train;
//	SM->ScaleCStep = ScaleCStep_train;
//
//	if ((ScaleStep_train == 0) || (ScaleCStep_train == 0))
//	{
//		Status = TM_GetAutoScaleStep(PyramidT[0], PyramidB[0], PyramidM[0], SM->ScaleRStep, SM->ScaleCStep);
//		if (Status != TM_STATUS_OK) {
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//
//
//		if (ScaleStep_train == 0)
//		{
//			TM_CorrectScale(SM->ScaleRMin, SM->ScaleRMax, SM->ScaleRStep);
//		}
//		if (ScaleCStep_train == 0)
//		{
//			TM_CorrectScale(SM->ScaleCMin, SM->ScaleCMax, SM->ScaleCStep);
//		}
//	}
//
//	int AngleAmount = (int)(SM->AngleExtent / SM->AngleStep) + 1;						//	要不要+1呢
//	int ScaleRAmount = (int)((SM->ScaleRMax - SM->ScaleRMin) / SM->ScaleRStep) + 1;
//	int ScaleCAmount = (int)((SM->ScaleCMax - SM->ScaleCMin) / SM->ScaleCStep) + 1;
//	for (int Y = 0; Y < NumLevelsOut; Y++)
//	{
//		//	越往金字塔上层，如果还使用同样的对比度，似乎噪音很比较多，于是我们放大下对比度,这个很有用，
//		int NewLowContrast = TM_Max((int)(LowThreshold_train  * powf(0.95f, (float)Y)), 5);
//		int NewHighContrast = TM_Max((int)(HighThreshold_train  * powf(0.95f, (float)Y)), 5);
//		SM->Node[Y].Width = PyramidT[Y].Width;
//		SM->Node[Y].Height = PyramidT[Y].Height;
//		SM->Node[Y].AngleAmount = AngleAmount;
//		SM->Node[Y].ScaleRAmount = ScaleRAmount;
//		SM->Node[Y].ScaleCAmount = ScaleCAmount;
//		SM->Node[Y].Reserved = -1;
//
//		//	使用共同的创建轮廓的函数
//		Status = IM_Create_Shape_Model_Contours(PyramidT[Y], PyramidB[Y], PyramidM[Y], NewLowContrast, NewHighContrast, Optimization_train, MinComponentSize_train >> Y, SM->Contours[Y]);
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
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//
//			}
//		}
//		if (Status != TM_STATUS_OK) {
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		
//		}
//
//		SM->Node[Y].Angle = (float *)calloc(SM->Node[Y].AngleAmount, sizeof(float));	//	其下面还有子指针的，所以也要用calloc
//		SM->Node[Y].ScaleR = (float *)calloc(SM->Node[Y].ScaleRAmount, sizeof(float));
//		SM->Node[Y].ScaleC = (float *)calloc(SM->Node[Y].ScaleCAmount, sizeof(float));
//		if (SM->Node[Y].Angle == NULL || SM->Node[Y].ScaleR == NULL || SM->Node[Y].ScaleC == NULL) {
//			Status = TM_STATUS_OUTOFMEMORY;
//			//
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		}
//
//
//		if (Y == 0)
//		{
//			for (int X = 0; X < AngleAmount; X++)
//			{
//				SM->Node[Y].Angle[X] = SM->AngleStart + X * SM->AngleStep;				//	最顶层的角度，按AngleStep进行量化
//			}
//			for (int X = 0; X < ScaleRAmount; X++)
//			{
//				SM->Node[Y].ScaleR[X] = SM->ScaleRMin + X * SM->ScaleRStep;				//	最顶层的角度，按AngleStep进行量化
//			}
//			for (int X = 0; X < ScaleCAmount; X++)
//			{
//				SM->Node[Y].ScaleC[X] = SM->ScaleCMin + X * SM->ScaleCStep;				//	最顶层的角度，按AngleStep进行量化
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
//			for (int X = 0; X < ScaleCAmount; X++)
//			{
//				SM->Node[Y].ScaleC[X] = SM->Node[Y - 1].ScaleC[X * 2];;
//			}
//		}
//		//	如果不预生成数据，从理论上说我们是不需要分配这个部分的内存的，但是为了后续的方便，我们在创建时分配他
//		//	这样我们可以用这个结构里的除了那几个指针之外的其他的数据（比如在合适的地方填充，然后可以后续调用）
//		//	注意这里的数量为：	量化后的角度数量 *  高度方向尺度数量  *  宽度方向尺度数量
//		//	对于大图，这里可能会有内存错误，因为分配不了这么多内存了
//		SM->Node[Y].NSRT = (Shape_RotatedTemplate *)calloc(SM->Node[Y].AngleAmount * SM->Node[Y].ScaleRAmount * SM->Node[Y].ScaleCAmount, sizeof(Shape_RotatedTemplate));
//		if (SM->Node[Y].NSRT == NULL) { 
//			Status = TM_STATUS_OUTOFMEMORY;	
//		//
//			if (Status != TM_STATUS_OK) {
//				this->Clear_Shape_Model();
//			}
//			if (PyramidT != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//				free(PyramidT);
//			}
//			if (PyramidB != NULL)			//	这个无论如何都是要释放的
//			{
//				TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//				free(PyramidB);
//			}
//			if (PyramidM != NULL)			//	这个无论如何都是要释放的
//			{
//				if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//				free(PyramidM);
//			}
//			if (TemplateB.Data != NULL)	free(TemplateB.Data);
//			//
//			this->istraining = 0;
//			return Status;
//		
//		}
//
//		//	预生成数据
//		if (Pregeneration_train != 0)
//		{
//			//#pragma omp parallel for
//			//	三个维度的模型数据文件
//			for (int ZZ = 0; ZZ < AngleAmount; ZZ++)
//			{
//				for (int YY = 0; YY < ScaleRAmount; YY++)
//				{
//					//	注意观察索引方向
//					int Index = ZZ * ScaleRAmount * ScaleCAmount + YY * ScaleCAmount;
//					for (int XX = 0; XX < ScaleCAmount; XX++)
//					{
//						int StatusOmp = TM_GetRotateImageInfo_WithBaseInfo(SM->Contours[Y], SM->Node[Y].Angle[ZZ], SM->Node[Y].ScaleR[YY], SM->Node[Y].ScaleC[XX], true, true, SM->Node[Y].NSRT[Index + XX]);
//						Status += StatusOmp;						//	omp语句里不容许goto语法，因此，我没用状态的返回值相加，也可以判断计算过程是否有失败的
//					}
//				}
//			}
//			if (Status != TM_STATUS_OK) {
//				if (Status != TM_STATUS_OK) {
//					this->Clear_Shape_Model();
//				}
//				if (PyramidT != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//					free(PyramidT);
//				}
//				if (PyramidB != NULL)			//	这个无论如何都是要释放的
//				{
//					TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//					free(PyramidB);
//				}
//				if (PyramidM != NULL)			//	这个无论如何都是要释放的
//				{
//					if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//					free(PyramidM);
//				}
//				if (TemplateB.Data != NULL)	free(TemplateB.Data);
//				//
//				this->istraining = 0;
//				return Status;
//			}
//		}
//		else
//		{
//			//	Do nothing
//		}
//		AngleAmount = (AngleAmount + 1) >> 1;			//	下一层的角度寻找的角度数量要减一半， +1这样就不会出现角度数量为0的情况了，
//		ScaleRAmount = (ScaleRAmount + 1) >> 1;
//		ScaleCAmount = (ScaleCAmount + 1) >> 1;
//	}
////FreeMemory:
//	if (Status != TM_STATUS_OK) {
//		this->Clear_Shape_Model();
//	}
//	if (PyramidT != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidT, NumLevelsOut, false);
//		free(PyramidT);
//	}
//	if (PyramidB != NULL)			//	这个无论如何都是要释放的
//	{
//		TM_FreeGaussPyramid(PyramidB, NumLevelsOut, false);
//		free(PyramidB);
//	}
//	if (PyramidM != NULL)			//	这个无论如何都是要释放的
//	{
//		if (HasMask == true)	TM_FreeGaussPyramid(PyramidM, NumLevelsOut, false);
//		free(PyramidM);
//	}
//	if (TemplateB.Data != NULL)	free(TemplateB.Data);
//	//
//	this->istraining = 0;
//	return Status;
//}







////back版本，相当于原来的Find_Shape_Model,roi由上层处理
int PMAlignTool::Find_Shape_Model(HBitmap *Src1, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *Score)
{
	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;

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
		////【抠图】
		//for (int r = 0; r < this->maskrect.height; r++) {
		//	uchar* datamask = this->ImageMaskCut.ptr<uchar>(r);
		//	//uchar* datasrc = srcmat.ptr<uchar>(r+ this->maskrect.y);
		//	uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
		//	//
		//	uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
		//	//
		//	int c = 0;
		//	for (; c < this->maskrect.width - 15; c += 16)
		//	{
		//		//[1]把字节数据读入并和相应的权重相乘
		//		__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->maskrect.x + c));
		//		__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(datamask + c));
		//		//
		//		if (_mm_testc_si128(_mm_adds_epi8(p1aL_mask, one_128_8), one_128_8) == true) {
		//			_mm_storeu_si128((__m128i *)(datasrccut + c), zero);
		//		}
		//		else if (_mm_testc_si128(p1aL_mask, one_128_8) == true) {
		//			_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
		//		}
		//		else {
		//			//p1aL_mask为0时,对应位置为grayvaloutside
		//			__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
		//			__m128i p1aL_outside;
		//			//
		//			__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, zero), multiparam_lo_128_8);
		//			__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
		//			p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
		//			//
		//			__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
		//			__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
		//			__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
		//			_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_result);
		//		}
		//	}
		//	for (; c < this->maskrect.width; c++) {
		//		if (datamask[c] == 0) {
		//			datasrccut[c] = 0;
		//		}
		//		else {
		//			datasrccut[c] = datasrc[c + (int)this->maskrect.x];
		//		}
		//	}
		//}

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

	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());




	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_run;



	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MinScore_run < 0.00f) || (MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((Greediness_run < 0.00f) || (Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MaxOverlap_run < 0.00f) || (MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}

	Shape_Model NM = *(Shape_Model *)ModelID;

	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)				NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据

	if (AngleStart_run > NM.AngleStart + NM.AngleExtent) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度大于模型的起点加搜索范围
	if (AngleStart_run + AngleExtent_run < NM.AngleStart) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度

	float AngleEnd = AngleStart_run + AngleExtent_run;
	if (AngleStart_run < NM.AngleStart)					AngleStart_run = NM.AngleStart;
	if (AngleEnd > NM.AngleStart + NM.AngleExtent)	AngleEnd = NM.AngleStart + NM.AngleExtent;
	AngleExtent_run = AngleEnd - AngleStart_run;

	int Status = TM_STATUS_OK;

	//	放在最前面定义这些变量，否则如果PyramidS和SearchIndex分配失败，是无法访问到这些变量的
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	unsigned short *NSRT_List = NULL;									//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;													//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));											//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//

	StartEnd *SearchIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));									//	每层的搜索角度的范围
	if ((PyramidS == NULL) || (SearchIndex == NULL)) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	最底层的角度的搜索对应的索引范围（量化）
	for (int X = 0; X < NM.Node[0].AngleAmount; X++)
	{
		if (AngleStart_run <= NM.Node[0].Angle[X])
		{
			SearchIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].AngleAmount - 1; X >= 0; X--)
	{
		if (AngleStart_run + AngleExtent_run >= NM.Node[0].Angle[X])
		{
			SearchIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchIndex[Y].Start = (SearchIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchIndex[Y - 1].End])
			{
				SearchIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
				break;
			}
		}
	}

	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
	}



	if (Status != TM_STATUS_OK) {
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	for (int Y = NumLevelsOut - 1, Flag = 0; Y >= 0; Y--)
	{
		if (Flag != 0)	break;
		for (int Z = SearchIndex[Y].Start; Z <= SearchIndex[Y].End; Z++)
		{
			int ValidW_T = PyramidS[Y].Width - NM.Node[Y].NSRT[Z].Width + 1;
			int	ValidH_T = PyramidS[Y].Height - NM.Node[Y].NSRT[Z].Height + 1;				//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))											//	旋转后的模板有可能大于原图的，所以要判断的
			{
				StartLevel = Y;
				Flag = -1;
				break;
			}
		}
		if (StartLevel != -1)	break;
	}

	if (StartLevel == -1) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转的角度数量是确定的
		NSRT_Amount = SearchIndex[StartLevel].End - SearchIndex[StartLevel].Start + 1;
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (SearchIndex != NULL)	free(SearchIndex);
			if (LocalMax != NULL)	free(LocalMax);
			if (TempScore != NULL)		free(TempScore);
			if (Cadidate != NULL)		free(Cadidate);
			if (CadidateT != NULL)		free(CadidateT);
			if (GradX_S != NULL)		free(GradX_S);
			if (GradY_S != NULL)		free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		for (int Z = SearchIndex[StartLevel].Start; Z <= SearchIndex[StartLevel].End; Z++)
		{
			//	为了速度，我们考虑不排序，不删除重复的点，这样结果可能有所不同
			Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Z], 1.0f, 1.0f, true, false, NSRT[Z - SearchIndex[StartLevel].Start]);
			if (Status != TM_STATUS_OK) {
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	填充对应位置的一些辅助数据，以方便后续使用
			NM.Node[StartLevel].NSRT[Z].Left = NSRT[Z - SearchIndex[StartLevel].Start].Left;
			NM.Node[StartLevel].NSRT[Z].Top = NSRT[Z - SearchIndex[StartLevel].Start].Top;
			NM.Node[StartLevel].NSRT[Z].Width = NSRT[Z - SearchIndex[StartLevel].Start].Width;
			NM.Node[StartLevel].NSRT[Z].Height = NSRT[Z - SearchIndex[StartLevel].Start].Height;
		}
	}
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点
																												//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	for (int Z = SearchIndex[StartLevel].Start; Z <= SearchIndex[StartLevel].End; Z++)							//	遍历顶层金字塔的每个角度值				
	{
		Shape_RotatedTemplate RT;
		if (NM.Pregeneration != 0)
			RT = NM.Node[StartLevel].NSRT[Z];
		else
			RT = NSRT[Z - SearchIndex[StartLevel].Start];
		//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
		//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
		if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
		if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息
	if ((TempScore == NULL) || (Cadidate == NULL) || (GradX_S == NULL) || (CadidateT == NULL) || (GradY_S == NULL) || (LocalMax == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	第一步： 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);
	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	}

	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(MinScore_run, StartLevel, NumLevelsOut, 0.95f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int Z = SearchIndex[StartLevel].Start; Z <= SearchIndex[StartLevel].End; Z++)
	{
		Shape_RotatedTemplate RT;
		if (NM.Pregeneration != 0)
			RT = NM.Node[StartLevel].NSRT[Z];
		else
			RT = NSRT[Z - SearchIndex[StartLevel].Start];
		int ValidW_T = SrcW_T - RT.Width + 1;
		int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
		if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
		{
			//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
			Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
			if (Status != TM_STATUS_OK) {
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}

			//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其假如到候选点队列中
			int Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
			if (Status != TM_STATUS_OK) {
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}

			//	 All scores exceeding this threshold are combined into regions in the search space.In these regions, local maxima of the match metric are computed by comparing the scores ofa certain set
			//	of parameters with scores of neighboring transformation parameters.The resulting local maxima correspond to the found instances ofthe model in the coarsest discretization of

			int	CadidateAmountT = 0;
			for (int Y = 0; Y < ValidH_T; Y++)
			{
				int Index = Y * ValidW_T;
				for (int X = 0; X < ValidW_T; X++)
				{
					//	首先是局部最大值，其次还要大于最小得分
					if (TempScore[Index + X] == LocalMax[Index + X] && TempScore[Index + X] >= NewMinScore)
					{
						CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
						CadidateT[CadidateAmountT].AngleIndex = Z;						//	临时的角度值，大家都一样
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


	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
		//
				//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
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
					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1)
					{
						Flag = false;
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


	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	for (int Z = StartLevel - 1; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
		int ValidAmount = 0, SearchAngleIndex = 2;		//	如果后续发现角度有问题，可适当增加SearchAngleIndex的值		
														//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
														//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (unsigned short *)malloc(NM.Node[Z].AngleAmount * sizeof(unsigned short));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				// 
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为65535
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * sizeof(unsigned short));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int Index = Cadidate[K].AngleIndex;
				int StartIndex = TM_Max(Index * 2 - SearchAngleIndex, SearchIndex[Z].Start);
				int EndIndex = TM_Min(Index * 2 + SearchAngleIndex, SearchIndex[Z].End);
				for (int I = StartIndex; I <= EndIndex; I++)
				{
					if (NSRT_List[I] == 65535)			//	说明之前没有处理过这个角度
					{
						NSRT_List[I] = NSRT_Amount;		//	把这个位置的赋值为对应的索引
						NSRT_Amount++;					//	数量加1 
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}

			for (int I = 0; I < NM.Node[Z].AngleAmount; I++)
			{
				if (NSRT_List[I] != 65535)				//	说明这个角度需要计算旋转后的模版数据
				{
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[I], 1.0f, 1.0f, true, false, NSRT[NSRT_List[I]]);
					if (Status != TM_STATUS_OK) {
						//
						if (SearchIndex != NULL)	free(SearchIndex);
						if (LocalMax != NULL)	free(LocalMax);
						if (TempScore != NULL)		free(TempScore);
						if (Cadidate != NULL)		free(Cadidate);
						if (CadidateT != NULL)		free(CadidateT);
						if (GradX_S != NULL)		free(GradX_S);
						if (GradY_S != NULL)		free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}
					//	记录相关数据
					NM.Node[Z].NSRT[I].Left = NSRT[NSRT_List[I]].Left;
					NM.Node[Z].NSRT[I].Top = NSRT[NSRT_List[I]].Top;
					NM.Node[Z].NSRT[I].Width = NSRT[NSRT_List[I]].Width;
					NM.Node[Z].NSRT[I].Height = NSRT[NSRT_List[I]].Height;
				}
			}
		}

		//	计算该层对应的量化角度值，无需计算响应表了，因为是局部计算

		ValidAmount = 0;
		//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);
			//Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);

		}
		if (Status != TM_STATUS_OK) {
			//
			if (SearchIndex != NULL)	free(SearchIndex);
			if (LocalMax != NULL)	free(LocalMax);
			if (TempScore != NULL)		free(TempScore);
			if (Cadidate != NULL)		free(Cadidate);
			if (CadidateT != NULL)		free(CadidateT);
			if (GradX_S != NULL)		free(GradX_S);
			if (GradY_S != NULL)		free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		float NewMinScore = TM_GetMinScore(MinScore_run, Z, NumLevelsOut, 0.95f);
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Cadidate[K].AngleIndex];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(Cadidate[K].AngleIndex * 2, NM.Node[Z].AngleAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			int Index = Cadidate[K].AngleIndex;
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartIndex = TM_Max(Index * 2 - SearchAngleIndex, SearchIndex[Z].Start);
			int EndIndex = TM_Min(Index * 2 + SearchAngleIndex, SearchIndex[Z].End);

			MatchResult MR;
			MR.AngleIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;

			for (int I = StartIndex; I <= EndIndex; I++)														//	对于每一个角度
			{
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration != 0)
					RT = NM.Node[Z].NSRT[I];
				else
					RT = NSRT[NSRT_List[I]];
				int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
				for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界
				{
					if (Y >= 0)
					{
						StartYY = Y;
						break;
					}
				}
				for (int Y = EndY; Y >= StartY; Y--)
				{
					if ((Y + RT.Height) <= PyramidS[Z].Height)
					{
						EndYY = Y;
						break;
					}
				}
				for (int X = StartX; X <= EndX; X++)
				{
					if (X >= 0)
					{
						StartXX = X;
						break;
					}
				}
				for (int X = EndX; X >= StartX; X--)
				{
					if ((X + RT.Width) <= PyramidS[Z].Width)
					{
						EndXX = X;
						break;
					}
				}
				if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
				{

					Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, I, 0, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);

					//Status = TM_Shape_UpdateLocalMaxInfo(PyramidS[Z], RT, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
					if (Status != TM_STATUS_OK) {
						//
						if (SearchIndex != NULL)	free(SearchIndex);
						if (LocalMax != NULL)	free(LocalMax);
						if (TempScore != NULL)		free(TempScore);
						if (Cadidate != NULL)		free(Cadidate);
						if (CadidateT != NULL)		free(CadidateT);
						if (GradX_S != NULL)		free(GradX_S);
						if (GradY_S != NULL)		free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}
				}
			}
			//	最大值的得分大于要求的最小的得分值，将其假如到候选队列中
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
			}
		}
		CadidateAmount = ValidAmount;

		//	我们在计算前根据坐标和角度信息再来进行一次筛选，进一步减少候选点
		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
					//
			if (SearchIndex != NULL)	free(SearchIndex);
			if (LocalMax != NULL)	free(LocalMax);
			if (TempScore != NULL)		free(TempScore);
			if (Cadidate != NULL)		free(Cadidate);
			if (CadidateT != NULL)		free(CadidateT);
			if (GradX_S != NULL)		free(GradX_S);
			if (GradY_S != NULL)		free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		else
		{
			int ValidAmount = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmount - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1)
						{
							Flag = false;
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmount++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmount;
		}
	}


	//	处理完成后再按照重叠程度处理一次
	if (CadidateAmount > 1)
	{
		int ValidAmount = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[0].Rect.Right - NM.Contours[0].Rect.Left + 1;
		int ContoursH = NM.Contours[0].Rect.Bottom - NM.Contours[0].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			PointF Center1, Center2;
			float Angle1, Angle2;
			Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex];
			//	Cadidate[Y]里保存的坐标是左上角的
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			for (int X = 0; X < ValidAmount; X++)
			{
				Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				//	计算任意两个多边形的重叠面积
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, ContoursW, ContoursH, Angle1, Center2, ContoursW, ContoursH, Angle2);
				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH + ContoursW * ContoursH - OverlapArea;
				if (OverlapArea > UnionArea * MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmount] = Cadidate[Y];
				ValidAmount++;
			}
		}
		CadidateAmount = ValidAmount;
	}
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;													//	如果最后得到的候选点小于需要的候选点，改变候选点的数量

	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
	}


	//SubPixel_run == true
	if (0)		//	亚像素
	{
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }

			NSRT_List = (unsigned short *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(unsigned short));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
							//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为255，2个字节都为255，则转换为ushort类型为65535
			memset(NSRT_List, 255, NM.Node[0].AngleAmount * sizeof(unsigned short));
			NSRT_Amount = 0;
			for (int Z = 0; Z < NumMatchesResult; Z++)
			{
				int Index = Cadidate[Z].AngleIndex;
				int StartIndex = TM_Max(Index - 1, SearchIndex[0].Start);
				int EndIndex = TM_Min(Index + 1, SearchIndex[0].End);
				for (int I = StartIndex; I <= EndIndex; I++)
				{
					if (NSRT_List[I] == 65535)			//	说明之前没有处理过这个角度
					{
						NSRT_List[I] = NSRT_Amount;		//	把这个位置的赋值为对应的索引
						NSRT_Amount++;					//	数量加1 
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
							//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			for (int I = 0; I < NM.Node[0].AngleAmount; I++)
			{
				if (NSRT_List[I] != 65535)				//	说明这个角度需要计算旋转后的模版数据
				{
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[I], 1.0f, 1.0f, true, false, NSRT[NSRT_List[I]]);
					if (Status != TM_STATUS_OK) {
						//
						if (SearchIndex != NULL)	free(SearchIndex);
						if (LocalMax != NULL)	free(LocalMax);
						if (TempScore != NULL)		free(TempScore);
						if (Cadidate != NULL)		free(Cadidate);
						if (CadidateT != NULL)		free(CadidateT);
						if (GradX_S != NULL)		free(GradX_S);
						if (GradY_S != NULL)		free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}
					//	记录相关数据
					NM.Node[0].NSRT[I].Left = NSRT[NSRT_List[I]].Left;
					NM.Node[0].NSRT[I].Top = NSRT[NSRT_List[I]].Top;
					NM.Node[0].NSRT[I].Width = NSRT[NSRT_List[I]].Width;
					NM.Node[0].NSRT[I].Height = NSRT[NSRT_List[I]].Height;
				}
			}
		}


		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
			if ((AngleIndex - 1 >= SearchIndex[0].Start) && (AngleIndex + 1 <= SearchIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[AngleIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[AngleIndex - 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[AngleIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[AngleIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[AngleIndex - 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[AngleIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[0].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[0].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].Angle[AngleIndex - 1], NM.Node[0].Angle[AngleIndex - 0], NM.Node[0].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}

			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex]];
				}
				else
				{
					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex];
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
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}
	//	最终输出的Rol和Column是图像的中心，我们认为中心是2 * R + 1 = W以及 2 * R + 1 = H
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float Angle = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
		float SinValue = sinf(Angle / 180.0f * TM_PI);
		float CosValue = cosf(Angle / 180.0f * TM_PI);
		float Width = TM_AbsF(SinValue) * NM.Height + TM_AbsF(CosValue) * NM.Width;
		float Height = TM_AbsF(SinValue) * NM.Width + TM_AbsF(CosValue) * NM.Height;
		Row[Y] = Row[Y] - NM.Node[0].NSRT[Cadidate[Y].AngleIndex].Top + (Height - 1) * 0.5f;			//	输出为适当的形式
		Column[Y] = Column[Y] - NM.Node[0].NSRT[Cadidate[Y].AngleIndex].Left + (Width - 1) * 0.5f;
	}
	//FreeMemory:
	if (SearchIndex != NULL)	free(SearchIndex);
	if (LocalMax != NULL)	free(LocalMax);
	if (TempScore != NULL)		free(TempScore);
	if (Cadidate != NULL)		free(Cadidate);
	if (CadidateT != NULL)		free(CadidateT);
	if (GradX_S != NULL)		free(GradX_S);
	if (GradY_S != NULL)		free(GradY_S);
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		free(PyramidS);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		free(NSRT);
	}
	if (NSRT_List != NULL)	free(NSRT_List);
	//
	this->isrunning = 0;
	return Status;
}




////back版本，相当于原来的Find_Aniso_Shape_Model_bak,roi由上层处理
int PMAlignTool::Find_Aniso_Shape_Model(HBitmap *Src1, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *ScaleR, float *ScaleC, float *Score)
{
	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;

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
		////【抠图】
		//for (int r = 0; r < this->maskrect.height; r++) {
		//	uchar* datamask = this->ImageMaskCut.ptr<uchar>(r);
		//	//uchar* datasrc = srcmat.ptr<uchar>(r+ this->maskrect.y);
		//	uchar* datasrc = Src1->Data + int(r + this->maskrect.y)*Src1->Stride;
		//	//
		//	uchar* datasrccut = srcmat_cut.ptr<uchar>(r);
		//	//
		//	int c = 0;
		//	for (; c < this->maskrect.width - 15; c += 16)
		//	{
		//		//[1]把字节数据读入并和相应的权重相乘
		//		__m128i p1aL_input = _mm_loadu_si128((__m128i *)(datasrc + (int)this->maskrect.x + c));
		//		__m128i p1aL_mask = _mm_loadu_si128((__m128i *)(datamask + c));
		//		//
		//		if (_mm_testc_si128(_mm_adds_epi8(p1aL_mask, one_128_8), one_128_8) == true) {
		//			_mm_storeu_si128((__m128i *)(datasrccut + c), zero);
		//		}
		//		else if (_mm_testc_si128(p1aL_mask, one_128_8) == true) {
		//			_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_input);
		//		}
		//		else {
		//			//p1aL_mask为0时,对应位置为grayvaloutside
		//			__m128i p1aL_outside_flag = _mm_sub_epi8(one_128_8, p1aL_mask);
		//			__m128i p1aL_outside;
		//			//
		//			__m128i p1aL_outside_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_outside_flag, zero), multiparam_lo_128_8);
		//			__m128i p1aL_outside_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_outside_flag, 8), outsidesrli), multiparam_lo_hi_128_8);
		//			p1aL_outside = _mm_or_si128(p1aL_outside_Low, p1aL_outside_High);
		//			//
		//			__m128i p1aL_result_Low = _mm_shuffle_epi8(_mm_mullo_epi16(p1aL_input, p1aL_mask), multiparam_lo_128_8);
		//			__m128i p1aL_result_High = _mm_shuffle_epi8(_mm_mullo_epi16(_mm_srli_epi16(p1aL_input, 8), _mm_srli_epi16(p1aL_mask, 8)), multiparam_lo_hi_128_8);
		//			__m128i p1aL_result = _mm_adds_epi8(p1aL_outside, _mm_or_si128(p1aL_result_Low, p1aL_result_High));   //原始版本调用_mm_blendv_epi8
		//			_mm_storeu_si128((__m128i *)(datasrccut + c), p1aL_result);
		//		}
		//	}
		//	for (; c < this->maskrect.width; c++) {
		//		if (datamask[c] == 0) {
		//			datasrccut[c] = 0;
		//		}
		//		else {
		//			datasrccut[c] = datasrc[c + (int)this->maskrect.x];
		//		}
		//	}
		//}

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

	time0 = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
	start = static_cast<double>(cv::getTickCount());



	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_run;




	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MinScore_run < 0.00f) || (MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((Greediness_run < 0.00f) || (Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MaxOverlap_run < 0.00f) || (MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (ScaleMin_run < 0.1f)			ScaleMin_run = 0.1f;
	if (ScaleMax_run > 10)				ScaleMax_run = 10;
	if (ScaleCMin_run < 0.1f)			ScaleCMin_run = 0.1f;
	if (ScaleCMax_run > 10)				ScaleCMax_run = 10;

	Shape_Model NM = *(Shape_Model *)ModelID;

	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)				NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据

	if (AngleStart_run > NM.AngleStart + NM.AngleExtent) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度大于模型的起点加搜索范围
	if (AngleStart_run + AngleExtent_run < NM.AngleStart) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度加搜索范围小于模型的起始角度

	float AngleEnd = AngleStart_run + AngleExtent_run;
	if (AngleStart_run < NM.AngleStart)					AngleStart_run = NM.AngleStart;
	if (AngleEnd > NM.AngleStart + NM.AngleExtent)	AngleEnd = NM.AngleStart + NM.AngleExtent;
	AngleExtent_run = AngleEnd - AngleStart_run;


	if (ScaleMin_run > NM.ScaleRMax) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度大于模型的起点加搜索范围
	if (ScaleMax_run < NM.ScaleRMin) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度
	if (ScaleCMin_run > NM.ScaleCMax) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度大于模型的起点加搜索范围
	if (ScaleCMax_run < NM.ScaleCMin) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度

	if (ScaleMin_run < NM.ScaleRMin)					ScaleMin_run = NM.ScaleRMin;
	if (ScaleMax_run > NM.ScaleRMax)					ScaleMax_run = NM.ScaleRMax;
	if (ScaleCMin_run < NM.ScaleCMin)					ScaleCMin_run = NM.ScaleCMin;
	if (ScaleCMax_run > NM.ScaleCMax)					ScaleCMax_run = NM.ScaleCMax;

	int Status = TM_STATUS_OK;

	//	放在最前面定义这些变量，否则如果PyramidS和SearchAngleIndex分配失败，是无法访问到这些变量的
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;													//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	HBitmap *PyramidSMask = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	//
	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	StartEnd *SearchScaleCIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围

	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL) || (SearchScaleCIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	最底层的角度的搜索对应的索引范围（量化）
	for (int X = 0; X < NM.Node[0].AngleAmount; X++)
	{
		if (AngleStart_run <= NM.Node[0].Angle[X])
		{
			SearchAngleIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].AngleAmount - 1; X >= 0; X--)
	{
		if (AngleStart_run + AngleExtent_run >= NM.Node[0].Angle[X])
		{
			SearchAngleIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchAngleIndex[Y].Start = (SearchAngleIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchAngleIndex[Y - 1].End])
			{
				SearchAngleIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
				break;
			}
		}
	}

	for (int X = 0; X < NM.Node[0].ScaleRAmount; X++)
	{
		if (ScaleMin_run <= NM.Node[0].ScaleR[X])
		{
			SearchScaleRIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].ScaleRAmount - 1; X >= 0; X--)
	{
		if (ScaleMax_run >= NM.Node[0].ScaleR[X])
		{
			SearchScaleRIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchScaleRIndex[Y].Start = (SearchScaleRIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].ScaleRAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].ScaleR[X] <= NM.Node[Y - 1].ScaleR[SearchScaleRIndex[Y - 1].End])
			{
				SearchScaleRIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleRAmount - 1);
				break;
			}
		}
	}

	for (int X = 0; X < NM.Node[0].ScaleCAmount; X++)
	{
		if (ScaleCMin_run <= NM.Node[0].ScaleC[X])
		{
			SearchScaleCIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].ScaleCAmount - 1; X >= 0; X--)
	{
		if (ScaleCMax_run >= NM.Node[0].ScaleC[X])
		{
			SearchScaleCIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchScaleCIndex[Y].Start = (SearchScaleCIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].ScaleCAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].ScaleC[X] <= NM.Node[Y - 1].ScaleC[SearchScaleCIndex[Y - 1].End])
			{
				SearchScaleCIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleCAmount - 1);
				break;
			}
		}
	}

	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
	if (this->flagMask != 0) {
		//有搜索区域
		Status = TM_CreateGaussPyramid(*Mask, PyramidSMask, NumLevelsOut, true);
	}



	if (Status != TM_STATUS_OK) {
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	找到合适的起始搜索金字塔层数
	int StartLevel = -1;


	for (int K = NumLevelsOut - 1, Flag = 0; K >= 0; K--)
	{
		if (Flag != 0)	break;
		for (int Z = SearchAngleIndex[K].Start; Z <= SearchAngleIndex[K].End; Z++)
		{
			for (int Y = SearchScaleRIndex[K].Start; Y <= SearchScaleRIndex[K].End; Y++)
			{
				int Index = Z * NM.Node[K].ScaleRAmount * NM.Node[K].ScaleCAmount + Y * NM.Node[K].ScaleCAmount;
				for (int X = SearchScaleCIndex[K].Start; X <= SearchScaleCIndex[K].End; X++)
				{
					int ValidW_T = PyramidS[K].Width - NM.Node[K].NSRT[Index + X].Width + 1;
					int	ValidH_T = PyramidS[K].Height - NM.Node[K].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
					if ((ValidW_T > 0) && (ValidH_T > 0))													//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = K;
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
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1) * (SearchScaleCIndex[StartLevel].End - SearchScaleCIndex[StartLevel].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
			if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
			if (LocalMax != NULL)		free(LocalMax);
			if (TempScore != NULL)			free(TempScore);
			if (Cadidate != NULL)			free(Cadidate);
			if (CadidateT != NULL)			free(CadidateT);
			if (GradX_S != NULL)			free(GradX_S);
			if (GradY_S != NULL)			free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}

		for (int Z = SearchAngleIndex[StartLevel].Start, Pos = 0; Z <= SearchAngleIndex[StartLevel].End; Z++)
		{
			for (int Y = SearchScaleRIndex[StartLevel].Start; Y <= SearchScaleRIndex[StartLevel].End; Y++)
			{
				int Index = Z * NM.Node[StartLevel].ScaleRAmount * NM.Node[StartLevel].ScaleCAmount + Y * NM.Node[StartLevel].ScaleCAmount;
				for (int X = SearchScaleCIndex[StartLevel].Start; X <= SearchScaleCIndex[StartLevel].End; X++)
				{
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Z], NM.Node[StartLevel].ScaleR[Y], NM.Node[StartLevel].ScaleC[X], true, false, NSRT[Pos]);
					if (Status != TM_STATUS_OK) {
						if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
						if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
						if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
						if (LocalMax != NULL)		free(LocalMax);
						if (TempScore != NULL)			free(TempScore);
						if (Cadidate != NULL)			free(Cadidate);
						if (CadidateT != NULL)			free(CadidateT);
						if (GradX_S != NULL)			free(GradX_S);
						if (GradY_S != NULL)			free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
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
	}
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点
																												//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	for (int Z = SearchAngleIndex[StartLevel].Start, Pos = 0; Z <= SearchAngleIndex[StartLevel].End; Z++)
	{
		for (int Y = SearchScaleRIndex[StartLevel].Start; Y <= SearchScaleRIndex[StartLevel].End; Y++)
		{
			int Index = Z * NM.Node[StartLevel].ScaleRAmount * NM.Node[StartLevel].ScaleCAmount + Y * NM.Node[StartLevel].ScaleCAmount;
			for (int X = SearchScaleCIndex[StartLevel].Start; X <= SearchScaleCIndex[StartLevel].End; X++)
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
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	第一步： 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
		//zhangyuantest
	if (this->flagMask == 0) {
		//无搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);
	}
	else {
		//有搜索区域
		TM_Edge_Sobel_Src(PyramidS[StartLevel], PyramidSMask[StartLevel], GradX_S, GradY_S, NM.MinContrast);
		//TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	}

	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(MinScore_run, StartLevel, NumLevelsOut, 0.98f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值

	for (int Z = SearchAngleIndex[StartLevel].Start, Pos = 0; Z <= SearchAngleIndex[StartLevel].End; Z++)
	{
		for (int Y = SearchScaleRIndex[StartLevel].Start; Y <= SearchScaleRIndex[StartLevel].End; Y++)
		{
			int Index = Z * NM.Node[StartLevel].ScaleRAmount * NM.Node[StartLevel].ScaleCAmount + Y * NM.Node[StartLevel].ScaleCAmount;
			for (int X = SearchScaleCIndex[StartLevel].Start; X <= SearchScaleCIndex[StartLevel].End; X++)
			{
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration != 0)
					RT = NM.Node[StartLevel].NSRT[Index + X];
				else
					RT = NSRT[Pos++];
				int ValidW_T = SrcW_T - RT.Width + 1;
				int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
				if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
				{
					//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
					Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
					if (Status != TM_STATUS_OK) {
						if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
						if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
						if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
						if (LocalMax != NULL)		free(LocalMax);
						if (TempScore != NULL)			free(TempScore);
						if (Cadidate != NULL)			free(Cadidate);
						if (CadidateT != NULL)			free(CadidateT);
						if (GradX_S != NULL)			free(GradX_S);
						if (GradY_S != NULL)			free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}

					//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其假如到候选点队列中			
					Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
					if (Status != TM_STATUS_OK) {
						if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
						if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
						if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
						if (LocalMax != NULL)		free(LocalMax);
						if (TempScore != NULL)			free(TempScore);
						if (Cadidate != NULL)			free(Cadidate);
						if (CadidateT != NULL)			free(CadidateT);
						if (GradX_S != NULL)			free(GradX_S);
						if (GradY_S != NULL)			free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}

					int CadidateAmountT = 0;
					for (int YY = 0; YY < ValidH_T; YY++)
					{
						int Index = YY * ValidW_T;
						for (int XX = 0; XX < ValidW_T; XX++)
						{
							if (TempScore[Index + XX] > NewMinScore && TempScore[Index + XX] == LocalMax[Index + XX])
							{
								CadidateT[CadidateAmountT].Score = TempScore[Index + XX];		//	临时的得分
								CadidateT[CadidateAmountT].AngleIndex = Z;						//	临时的角度值，大家都一样
								CadidateT[CadidateAmountT].ScaleRIndex = Y;						//	临时的缩放值，大家都一样
								CadidateT[CadidateAmountT].ScaleCIndex = X;
								CadidateT[CadidateAmountT].Col = (float)XX;
								CadidateT[CadidateAmountT].Row = (float)YY;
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
	}


	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
		//
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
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
					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleCIndex - Cadidate[X].ScaleCIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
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

	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	for (int Z = StartLevel - 1; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;

			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount * sizeof(int));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
				int StartScaleCIndex = TM_Max(Cadidate[K].ScaleCIndex * 2 - 2, SearchScaleCIndex[Z].Start);
				int EndScaleCIndex = TM_Min(Cadidate[K].ScaleCIndex * 2 + 2, SearchScaleCIndex[Z].End);

				for (int ZZ = StartAngleIndex; ZZ <= EndAngleIndex; ZZ++)
				{
					for (int YY = StartScaleRIndex; YY <= EndScaleRIndex; YY++)
					{
						int Index = ZZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + YY * NM.Node[Z].ScaleCAmount;
						for (int XX = StartScaleCIndex; XX <= EndScaleCIndex; XX++)
						{
							if (NSRT_List[Index + XX] == -1)					//	说明之前没有处理过这个角度
							{
								NSRT_List[Index + XX] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
								NSRT_Amount++;								//	数量加1 
							}
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			for (int ZZ = 0; ZZ < NM.Node[Z].AngleAmount; ZZ++)
			{
				for (int YY = 0; YY < NM.Node[Z].ScaleRAmount; YY++)
				{
					int Index = ZZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + YY * NM.Node[Z].ScaleCAmount;
					for (int XX = 0; XX < NM.Node[Z].ScaleCAmount; XX++)
					{
						if (NSRT_List[Index + XX] != -1)								//	说明这个角度需要计算旋转后的模版数据
						{
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[ZZ], NM.Node[Z].ScaleR[YY], NM.Node[Z].ScaleC[XX], true, false, NSRT[NSRT_List[Index + XX]]);
							if (Status != TM_STATUS_OK) {
								//
								if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
								if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
								if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
								if (LocalMax != NULL)		free(LocalMax);
								if (TempScore != NULL)			free(TempScore);
								if (Cadidate != NULL)			free(Cadidate);
								if (CadidateT != NULL)			free(CadidateT);
								if (GradX_S != NULL)			free(GradX_S);
								if (GradY_S != NULL)			free(GradY_S);
								if (PyramidS != NULL)
								{
									TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
									free(PyramidS);
								}
								if (NSRT != NULL)
								{
									for (int Z = 0; Z < NSRT_Amount; Z++)
									{
										if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
										if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
										if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
										if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
									}
									free(NSRT);
								}
								if (NSRT_List != NULL)	free(NSRT_List);
								//
								this->isrunning = 0;
								return Status;

							}				//	记录相关数据
							NM.Node[Z].NSRT[Index + XX].Left = NSRT[NSRT_List[Index + XX]].Left;
							NM.Node[Z].NSRT[Index + XX].Top = NSRT[NSRT_List[Index + XX]].Top;
							NM.Node[Z].NSRT[Index + XX].Width = NSRT[NSRT_List[Index + XX]].Width;
							NM.Node[Z].NSRT[Index + XX].Height = NSRT[NSRT_List[Index + XX]].Height;
						}
					}
				}
			}
		}
		////	计算该层对应的量化角度值，无需计算响应表了，因为是局部计算

				//zhangyuantest
		if (this->flagMask == 0) {
			//无搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		}
		else {
			//有搜索区域
			Status = TM_Edge_Sobel_Src(PyramidS[Z], PyramidSMask[Z], GradX_S, GradY_S, NM.MinContrast);
			//Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);

		}
		if (Status != TM_STATUS_OK) {
			//
			if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
			if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
			if (LocalMax != NULL)		free(LocalMax);
			if (TempScore != NULL)			free(TempScore);
			if (Cadidate != NULL)			free(Cadidate);
			if (CadidateT != NULL)			free(CadidateT);
			if (GradX_S != NULL)			free(GradX_S);
			if (GradY_S != NULL)			free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		float NewMinScore = TM_GetMinScore(MinScore_run, Z, NumLevelsOut, 0.98f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{

			//int L0, L1, T0, T1;
			//TM_Shape_GetPos(NM.Contours[Z + 1], NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex], NM.Node[Z + 1].Scale[Cadidate[K].ScaleRIndex], L0,T0);
			//TM_Shape_GetPos(NM.Contours[Z], NM.Node[Z].Angle[Cadidate[K].AngleIndex * 2], NM.Node[Z].Scale[Cadidate[K].ScaleRIndex * 2], L1, T1);
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount * NM.Node[Z + 1].ScaleCAmount + Cadidate[K].ScaleRIndex * NM.Node[Z + 1].ScaleCAmount + Cadidate[K].ScaleCIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosZ = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosY = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleCIndex * 2, SearchScaleCIndex[Z].Start, SearchScaleCIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + PosY * NM.Node[Z].ScaleCAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标

			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的

			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
			int StartScaleCIndex = TM_Max(Cadidate[K].ScaleCIndex * 2 - 2, SearchScaleCIndex[Z].Start);
			int EndScaleCIndex = TM_Min(Cadidate[K].ScaleCIndex * 2 + 2, SearchScaleCIndex[Z].End);

			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = MR.ScaleCIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;

			//	求所有角度范围和尺度范围内的最佳得分信息


			for (int ZZ = StartAngleIndex; ZZ <= EndAngleIndex; ZZ++)
			{
				for (int YY = StartScaleRIndex; YY <= EndScaleRIndex; YY++)
				{
					int Index = ZZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + YY * NM.Node[Z].ScaleCAmount;
					for (int XX = StartScaleCIndex; XX <= EndScaleCIndex; XX++)
					{
						Shape_RotatedTemplate RT;
						if (NM.Pregeneration != 0)
							RT = NM.Node[Z].NSRT[Index + XX];
						else
							RT = NSRT[NSRT_List[Index + XX]];

						int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;

						for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界
						{
							if (Y >= 0)
							{
								StartYY = Y;
								break;
							}
						}
						for (int Y = EndY; Y >= StartY; Y--)
						{
							if ((Y + RT.Height) <= PyramidS[Z].Height)
							{
								EndYY = Y;
								break;
							}
						}
						for (int X = StartX; X <= EndX; X++)
						{
							if (X >= 0)
							{
								StartXX = X;
								break;
							}
						}
						for (int X = EndX; X >= StartX; X--)
						{
							if ((X + RT.Width) <= PyramidS[Z].Width)
							{
								EndXX = X;
								break;
							}
						}
						if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
						{
							Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, ZZ, YY, XX, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
							if (Status != TM_STATUS_OK) {
								//
								if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
								if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
								if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
								if (LocalMax != NULL)		free(LocalMax);
								if (TempScore != NULL)			free(TempScore);
								if (Cadidate != NULL)			free(Cadidate);
								if (CadidateT != NULL)			free(CadidateT);
								if (GradX_S != NULL)			free(GradX_S);
								if (GradY_S != NULL)			free(GradY_S);
								if (PyramidS != NULL)
								{
									TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
									free(PyramidS);
								}
								if (NSRT != NULL)
								{
									for (int Z = 0; Z < NSRT_Amount; Z++)
									{
										if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
										if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
										if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
										if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
									}
									free(NSRT);
								}
								if (NSRT_List != NULL)	free(NSRT_List);
								//
								this->isrunning = 0;
								return Status;
							}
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

		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			//
			if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
			if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
			if (LocalMax != NULL)		free(LocalMax);
			if (TempScore != NULL)			free(TempScore);
			if (Cadidate != NULL)			free(Cadidate);
			if (CadidateT != NULL)			free(CadidateT);
			if (GradX_S != NULL)			free(GradX_S);
			if (GradY_S != NULL)			free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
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
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleCIndex - Cadidate[X].ScaleCIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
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

	//	处理完成后再按照重叠程度处理一次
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
			Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float ScaleR1 = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
			float ScaleC1 = NM.Node[0].ScaleC[Cadidate[Y].ScaleCIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[X].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[X].ScaleCIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float ScaleR2 = NM.Node[0].ScaleR[Cadidate[X].ScaleRIndex];
				float ScaleC2 = NM.Node[0].ScaleC[Cadidate[X].ScaleCIndex];

				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形啦计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * ScaleC1), (int)(ContoursH * ScaleR1), Angle1, Center2, (int)(ContoursW * ScaleC2), (int)(ContoursH * ScaleR2), Angle2);
				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * ScaleC1 * ScaleR1 + ContoursW * ContoursH * ScaleC2 * ScaleR2 - OverlapArea;
				if (OverlapArea > UnionArea * MaxOverlap_run)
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

	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;


	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
		ScaleR[Y] = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
		ScaleC[Y] = NM.Node[0].ScaleC[Cadidate[Y].ScaleCIndex];
	}


	//SubPixel_run == true
	if (0)		//	亚像素
	{
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }

			NSRT_List = (int *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount * sizeof(int));

			NSRT_Amount = 0;

			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
				int AngleIndex = Cadidate[Y].AngleIndex, ScaleRIndex = Cadidate[Y].ScaleRIndex, ScaleCIndex = Cadidate[Y].ScaleCIndex;
				if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
				{
					for (int X = -1; X <= 1; X++)
					{
						int Index = (AngleIndex + X) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + ScaleRIndex * NM.Node[0].ScaleCAmount + ScaleCIndex;
						if (NSRT_List[Index] == -1)
						{
							NSRT_List[Index] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
				if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
				{
					for (int X = -1; X <= 1; X++)
					{
						int Index = AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (ScaleRIndex + X) * NM.Node[0].ScaleCAmount + ScaleCIndex;
						if (NSRT_List[Index] == -1)
						{
							NSRT_List[Index] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}

				if ((ScaleCIndex - 1 >= SearchScaleCIndex[0].Start) && (ScaleCIndex + 1 <= SearchScaleCIndex[0].End))
				{
					for (int X = -1; X <= 1; X++)
					{
						int Index = AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + ScaleRIndex * NM.Node[0].ScaleCAmount + ScaleCIndex + X;
						if (NSRT_List[Index] == -1)
						{
							NSRT_List[Index] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}

			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}


			for (int ZZ = 0; ZZ < NM.Node[0].AngleAmount; ZZ++)
			{
				for (int YY = 0; YY < NM.Node[0].ScaleRAmount; YY++)
				{
					int Index = ZZ * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + YY * NM.Node[0].ScaleCAmount;
					for (int XX = 0; XX < NM.Node[0].ScaleCAmount; XX++)
					{
						if (NSRT_List[Index + XX] != -1)								//	说明这个角度需要计算旋转后的模版数据
						{
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[ZZ], NM.Node[0].ScaleR[YY], NM.Node[0].ScaleC[XX], true, false, NSRT[NSRT_List[Index + XX]]);
							if (Status != TM_STATUS_OK) {
								//
								if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
								if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
								if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
								if (LocalMax != NULL)		free(LocalMax);
								if (TempScore != NULL)			free(TempScore);
								if (Cadidate != NULL)			free(Cadidate);
								if (CadidateT != NULL)			free(CadidateT);
								if (GradX_S != NULL)			free(GradX_S);
								if (GradY_S != NULL)			free(GradY_S);
								if (PyramidS != NULL)
								{
									TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
									free(PyramidS);
								}
								if (NSRT != NULL)
								{
									for (int Z = 0; Z < NSRT_Amount; Z++)
									{
										if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
										if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
										if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
										if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
									}
									free(NSRT);
								}
								if (NSRT_List != NULL)	free(NSRT_List);
								//
								this->isrunning = 0;
								return Status;
							}				//	记录相关数据
							NM.Node[0].NSRT[Index + XX].Left = NSRT[NSRT_List[Index + XX]].Left;
							NM.Node[0].NSRT[Index + XX].Top = NSRT[NSRT_List[Index + XX]].Top;
							NM.Node[0].NSRT[Index + XX].Width = NSRT[NSRT_List[Index + XX]].Width;
							NM.Node[0].NSRT[Index + XX].Height = NSRT[NSRT_List[Index + XX]].Height;
						}
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
			if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 0) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex + 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 0) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex + 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[0].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[0].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].Angle[AngleIndex - 1], NM.Node[0].Angle[AngleIndex - 0], NM.Node[0].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}
			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
			if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex - 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 0) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex - 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 0) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							ScaleR[Y] = NM.Node[0].ScaleR[ScaleRIndex - 1];
						else
							ScaleR[Y] = NM.Node[0].ScaleR[ScaleRIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].ScaleR[ScaleRIndex - 1], NM.Node[0].ScaleR[ScaleRIndex - 0], NM.Node[0].ScaleR[ScaleRIndex + 1], Value0, Value1, Value2, ScaleR[Y]);
					}
				}
			}

			int ScaleCIndex = Cadidate[Y].ScaleCIndex;
			if ((ScaleCIndex - 1 >= SearchScaleCIndex[0].Start) && (ScaleCIndex + 1 <= SearchScaleCIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							ScaleC[Y] = NM.Node[0].ScaleC[ScaleCIndex - 1];
						else
							ScaleC[Y] = NM.Node[0].ScaleC[ScaleCIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].ScaleC[ScaleCIndex - 1], NM.Node[0].ScaleC[ScaleCIndex - 0], NM.Node[0].ScaleC[ScaleCIndex + 1], Value0, Value1, Value2, ScaleC[Y]);
					}
				}
			}



			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]];
				}
				else
				{
					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex];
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
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}

	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Height + CosValue * NM.Width) * ScaleC[Y];
		float Height = (SinValue * NM.Width + CosValue * NM.Height) * ScaleR[Y];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + (Height - 1) * 0.5f;
		Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + (Width - 1) * 0.5f;
	}

	//FreeMemory:
	if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
	if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
	if (LocalMax != NULL)		free(LocalMax);
	if (TempScore != NULL)			free(TempScore);
	if (Cadidate != NULL)			free(Cadidate);
	if (CadidateT != NULL)			free(CadidateT);
	if (GradX_S != NULL)			free(GradX_S);
	if (GradY_S != NULL)			free(GradY_S);
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		free(PyramidS);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		free(NSRT);
	}
	if (NSRT_List != NULL)	free(NSRT_List);
	//
	this->isrunning = 0;
	return Status;
}








////back版本，相当于原来的Find_Scaled_Shape_Model,roi由上层处理
int PMAlignTool::Find_Scaled_Shape_Model_bak(HBitmap *Src, int& NumMatchesResult, int& NumLevelsOut, float *Row, float *Column, float *Angle, float *Scale, float *Score)
{
	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;

	////zhangyuantest
	//cv::Mat srcmat(Src->Height, Src->Width, CV_8UC1, Src->Data, Src->Stride);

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
	}	//	比如原图旋转90度之类的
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
	}	//	起点角度大于模型的起点加搜索范围
	if (this->AngleStart_run + this->AngleExtent_run < NM.AngleStart) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度加搜索范围小于模型的起始角度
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
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		NumMatchesResult = 0;
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, this->NumLevels_run, true);
			std::free(PyramidS);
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
		//
		this->isrunning = 0;
		return Status;
	}
	//	最底层的角度的搜索对应的索引范围（量化）
	for (int X = 0; X < NM.Node[0].AngleAmount; X++) {
		if (this->AngleStart_run <= NM.Node[0].Angle[X]) {
			SearchAngleIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].AngleAmount - 1; X >= 0; X--) {
		if (this->AngleStart_run + this->AngleExtent_run >= NM.Node[0].Angle[X]) {
			SearchAngleIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++) {
		SearchAngleIndex[Y].Start = (SearchAngleIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--) {
			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchAngleIndex[Y - 1].End])
			{
				SearchAngleIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
				break;
			}
		}
	}
	//
	for (int X = 0; X < NM.Node[0].ScaleRAmount; X++) {
		if (this->ScaleMin_run <= NM.Node[0].ScaleR[X]) {
			if (TM_AbsF(this->ScaleMin_run - NM.Node[0].ScaleR[X]) < 1e-10) {
				SearchScaleRIndex[0].Start = TM_Max(X, 0);
				break;
			}
			else
			{
				SearchScaleRIndex[0].Start = TM_Max(X - 1, 0);
				break;
			}
		}
	}
	//
	for (int X = NM.Node[0].ScaleRAmount - 1; X >= 0; X--) {
		if (this->ScaleMax_run >= NM.Node[0].ScaleR[X]) {
			SearchScaleRIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++) {
		SearchScaleRIndex[Y].Start = (SearchScaleRIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].ScaleRAmount - 1; X >= 0; X--) {
			if (NM.Node[Y].ScaleR[X] <= NM.Node[Y - 1].ScaleR[SearchScaleRIndex[Y - 1].End]) {
				SearchScaleRIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleRAmount - 1);
				break;
			}
		}
	}





	//【2】在合适的最顶层金字塔做粗匹配
	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
	if (Status != TM_STATUS_OK) {
		//
		NumMatchesResult = 0;
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)			std::free(CadidateT);
		if (GradX_S != NULL)			std::free(GradX_S);
		if (GradY_S != NULL)			std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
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
		//
		this->isrunning = 0;
		return Status;
	}
	//	找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	for (int Z = NumLevelsOut - 1, Flag = 0; Z >= 0; Z--)
	{
		if (Flag != 0)	break;
		for (int Y = SearchAngleIndex[Z].Start, Pos = 0; Y <= SearchAngleIndex[Z].End; Y++)
		{
			int Index = Y * NM.Node[Z].ScaleRAmount;
			for (int X = SearchScaleRIndex[Z].Start; X <= SearchScaleRIndex[Z].End; X++)
			{
				int ValidW_T = PyramidS[Z].Width - NM.Node[Z].NSRT[Index + X].Width + 1;
				int	ValidH_T = PyramidS[Z].Height - NM.Node[Z].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
				if ((ValidW_T > 0) && (ValidH_T > 0))													//	旋转后的模板有可能大于原图的，所以要判断的
				{
					StartLevel = Z;
					Flag = 1;
					break;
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
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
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
		//
		this->isrunning = 0;
		return Status;
	}


	//
	//	分配顶层金字塔所需的旋转模版的数据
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
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)	std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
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
				//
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
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)		std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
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
						//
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
	//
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
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)		std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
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
		//
		this->isrunning = 0;
		return Status;
	}

	//	第一步： 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);



	//////zhangyuantest
	//cv::Mat GradX_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradX_S, PyramidS[StartLevel].Width * 4);
	//cv::Mat GradY_Smat(PyramidS[StartLevel].Height, PyramidS[StartLevel].Width, CV_32FC1, GradY_S, PyramidS[StartLevel].Width * 4);




	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(this->MinScore_run, StartLevel, NumLevelsOut, 0.95f);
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
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
					if (LocalMax != NULL)		std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)		std::free(Cadidate);
					if (CadidateT != NULL)		std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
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
						//
					this->isrunning = 0;
					return Status;
				}

				//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其加入到候选点队列中			
				Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
				if (Status != TM_STATUS_OK) {
					//
					NumMatchesResult = 0;
					//
					if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
					if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
					if (LocalMax != NULL)	std::free(LocalMax);
					if (TempScore != NULL)		std::free(TempScore);
					if (Cadidate != NULL)		std::free(Cadidate);
					if (CadidateT != NULL)std::free(CadidateT);
					if (GradX_S != NULL)		std::free(GradX_S);
					if (GradY_S != NULL)		std::free(GradY_S);
					if (PyramidS != NULL)
					{
						TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
						std::free(PyramidS);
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
					if (NSRT_List != NULL)std::free(NSRT_List);

					//if (SrcB.Data != NULL) free(SrcB.Data);
					//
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
		NumMatchesResult = 0;									//	注意赋值
		//
		if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
		if (LocalMax != NULL)		std::free(LocalMax);
		if (TempScore != NULL)	std::free(TempScore);
		if (Cadidate != NULL)		std::free(Cadidate);
		if (CadidateT != NULL)		std::free(CadidateT);
		if (GradX_S != NULL)		std::free(GradX_S);
		if (GradY_S != NULL)		std::free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			std::free(PyramidS);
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
			//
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










	//【3】
	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	for (int Z = StartLevel - 1; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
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
				if (SearchAngleIndex != NULL)std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)			std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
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
						//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * sizeof(int));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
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
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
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
						//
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
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						else {
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[J], NM.Node[Z].ScaleR[I], NM.Node[Z].ScaleR[I], true, false, NSRT[NSRT_List[Index + I]]);
						}
						//
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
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
							if (NSRT_List != NULL)std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
									//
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

		////计算该层对应的量化角度值，无需计算响应表了，因为是局部计算
		Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		if (Status != TM_STATUS_OK) {
			//
			NumMatchesResult = 0;
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)			std::free(TempScore);
			if (Cadidate != NULL)			std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)			std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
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
			if (NSRT_List != NULL)std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
					//
			this->isrunning = 0;
			return Status;

		}
		//
		float NewMinScore = TM_GetMinScore(this->MinScore_run, Z, NumLevelsOut, 0.9f);
		int ValidAmount = 0;

		////
		//vector<vector<double>> zhangyuantestin;
		//vector<vector<double>> zhangyuantestout;
		//vector<vector<double>> zhangyuantest;
		//for (int K = 0; K < CadidateAmount; K++)
		//{
		//	float scaleFactor1 = pow(0.5, Z+1);
		//	float x_0 = Cadidate[K].Col / scaleFactor1;
		//	float y_0 = Cadidate[K].Row / scaleFactor1;
		//	zhangyuantestin.push_back({ x_0,y_0, Cadidate[K].Score });
		//}


		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{

			//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1

//int L0, L1, T0, T1;
//TM_Shape_GetPos(NM.Contours[Z + 1], NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex], NM.Node[Z + 1].Scale[Cadidate[K].ScaleRIndex], L0,T0);
//TM_Shape_GetPos(NM.Contours[Z], NM.Node[Z].Angle[Cadidate[K].AngleIndex * 2], NM.Node[Z].Scale[Cadidate[K].ScaleRIndex * 2], L1, T1);
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount + Cadidate[K].ScaleRIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosY = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosY * NM.Node[Z].ScaleRAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
			//
			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;
			//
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
						Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, J, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
						//Status = TM_Shape_UpdateLocalMaxInfo(PyramidS[Z], RT, J, I, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
						if (Status != TM_STATUS_OK) {
							//
							NumMatchesResult = 0;
							//
							if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
							if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
							if (LocalMax != NULL)		std::free(LocalMax);
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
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
							if (NSRT_List != NULL)std::free(NSRT_List);

							//if (SrcB.Data != NULL) free(SrcB.Data);
									//
							this->isrunning = 0;
							return Status;
						}
					}
				}
			}
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
				//
				//float scaleFactor = pow(0.5, Z);
				//float x_0 = MR.Col / scaleFactor;
				//float y_0 = MR.Row / scaleFactor;
				//zhangyuantestout.push_back({ x_0,y_0, MR.Score });
			}

			//
		}
		CadidateAmount = ValidAmount;
		//整理匹配结果，保留有效匹配结果
		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
			if (LocalMax != NULL)		std::free(LocalMax);
			if (TempScore != NULL)		std::free(TempScore);
			if (Cadidate != NULL)		std::free(Cadidate);
			if (CadidateT != NULL)		std::free(CadidateT);
			if (GradX_S != NULL)		std::free(GradX_S);
			if (GradY_S != NULL)		std::free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				std::free(PyramidS);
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
			if (NSRT_List != NULL)std::free(NSRT_List);

			//if (SrcB.Data != NULL) free(SrcB.Data);
			//
			this->isrunning = 0;
			return Status;
		}
		else
		{

			int ValidAmountT = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);



			////zhangyuantest
			//for (int K = 0; K < CadidateAmount; K++)
			//{
			//	float scaleFactor1 = pow(0.5, Z);
			//	float x_0 = Cadidate[K].Col / scaleFactor1;
			//	float y_0 = Cadidate[K].Row / scaleFactor1;
			//	zhangyuantest.push_back({ x_0,y_0, Cadidate[K].Score });
			//}




			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmountT - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//if (Cadidate[Y].Col == Cadidate[X].Col && Cadidate[Y].Row == Cadidate[X].Row && (Cadidate[Y].AngleIndex == Cadidate[X].AngleIndex) && Cadidate[Y].ScaleRIndex == Cadidate[X].ScaleRIndex)
					//{
					//	Flag = false;	//	找到了相同的数据了，可以退出了
					//	break;
					//}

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







	//【4】处理完成后再按照重叠程度处理一次，非极大值抑制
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
				//	这里是做了简化的，没有用最小外接矩形啦计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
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



	////zhangyuantest
	//vector<double> Row_1(NumMatchesResult);
	//vector<double> Col_1(NumMatchesResult);
	//for (int i = 0; i < NumMatchesResult; i++) {
	//	float SinValue = TM_AbsF(sinf(Angle[i] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[i] / 180.0f * TM_PI));
	//	float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[i];
	//	float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[i];
	//	int NSRT_Index = Cadidate[i].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[i].ScaleRIndex;
	//	Row_1[i] = Row[i] - NM.Node[0].NSRT[NSRT_Index].Top + (Height - 1) * 0.5f;
	//	Col_1[i] = Column[i] - NM.Node[0].NSRT[NSRT_Index].Left + (Width - 1) * 0.5f;
	//}


	//【6】亚像素处理
	if (this->SubPixel_run == false)		//	亚像素  this->SubPixel_run == true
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
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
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
						//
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
				if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	std::free(SearchScaleRIndex);
				if (LocalMax != NULL)		std::free(LocalMax);
				if (TempScore != NULL)		std::free(TempScore);
				if (Cadidate != NULL)		std::free(Cadidate);
				if (CadidateT != NULL)		std::free(CadidateT);
				if (GradX_S != NULL)		std::free(GradX_S);
				if (GradY_S != NULL)		std::free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					std::free(PyramidS);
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
						//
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
							if (TempScore != NULL)		std::free(TempScore);
							if (Cadidate != NULL)		std::free(Cadidate);
							if (CadidateT != NULL)		std::free(CadidateT);
							if (GradX_S != NULL)		std::free(GradX_S);
							if (GradY_S != NULL)		std::free(GradY_S);
							if (PyramidS != NULL)
							{
								TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
								std::free(PyramidS);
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
									//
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
			if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 0) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex + 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 0) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex + 1) * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				///[zhangyuantest]
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[0].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[0].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].Angle[AngleIndex - 1], NM.Node[0].Angle[AngleIndex - 0], NM.Node[0].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}
			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
			if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[Y].ScaleRIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				///[zhangyuantest]
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) > 1e-3)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10) {
							Scale[Y] = NM.Node[0].ScaleR[ScaleRIndex - 1];
						}
						else {
							Scale[Y] = NM.Node[0].ScaleR[ScaleRIndex + 1];
						}
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].ScaleR[ScaleRIndex - 1], NM.Node[0].ScaleR[ScaleRIndex - 0], NM.Node[0].ScaleR[ScaleRIndex + 1], Value0, Value1, Value2, Scale[Y]);
					}
				}
			}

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

	////zhangyuantest
	//vector<double> Row_2(NumMatchesResult);
	//vector<double> Col_2(NumMatchesResult);
	//for (int i = 0; i < NumMatchesResult;i++) {
	//	float SinValue = TM_AbsF(sinf(Angle[i] / 180.0f * TM_PI));
	//	float CosValue = TM_AbsF(cosf(Angle[i] / 180.0f * TM_PI));
	//	float Width = (SinValue * NM.Height + CosValue * NM.Width) * Scale[i];
	//	float Height = (SinValue * NM.Width + CosValue * NM.Height) * Scale[i];
	//	int NSRT_Index = Cadidate[i].AngleIndex * NM.Node[0].ScaleRAmount + Cadidate[i].ScaleRIndex;
	//	//
	//	Row_2[i] = Row[i] - NM.Node[0].NSRT[NSRT_Index].Top + (Height - 1) * 0.5f;
	//	Col_2[i] = Column[i] - NM.Node[0].NSRT[NSRT_Index].Left + (Width - 1) * 0.5f;
	//}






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
		Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + (Height - 1) * 0.5f;
		Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + (Width - 1) * 0.5f;
	}




	//vector<double> Row_3(NumMatchesResult);
	//vector<double> Col_3(NumMatchesResult);
	//for (int i = 0; i < NumMatchesResult; i++) {
	//	Row_3[i] = Row[i];
	//	Col_3[i] = Column[i];
	//}






//FreeMemory:
	if (SearchAngleIndex != NULL)	std::free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)std::free(SearchScaleRIndex);
	if (LocalMax != NULL)		std::free(LocalMax);
	if (TempScore != NULL)		std::free(TempScore);
	if (Cadidate != NULL)		std::free(Cadidate);
	if (CadidateT != NULL)		std::free(CadidateT);
	if (GradX_S != NULL)		std::free(GradX_S);
	if (GradY_S != NULL)		std::free(GradY_S);
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		std::free(PyramidS);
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
			//
	this->isrunning = 0;
	return Status;
}




////back版本，相当于原来的Find_Shape_Model,roi由上层处理
int PMAlignTool::Find_Shape_Model_bak(HBitmap *Src, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *Score)
{
	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;


	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_run;



	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MinScore_run < 0.00f) || (MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((Greediness_run < 0.00f) || (Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MaxOverlap_run < 0.00f) || (MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}

	Shape_Model NM = *(Shape_Model *)ModelID;

	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)				NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据

	if (AngleStart_run > NM.AngleStart + NM.AngleExtent) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度大于模型的起点加搜索范围
	if (AngleStart_run + AngleExtent_run < NM.AngleStart) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度

	float AngleEnd = AngleStart_run + AngleExtent_run;
	if (AngleStart_run < NM.AngleStart)					AngleStart_run = NM.AngleStart;
	if (AngleEnd > NM.AngleStart + NM.AngleExtent)	AngleEnd = NM.AngleStart + NM.AngleExtent;
	AngleExtent_run = AngleEnd - AngleStart_run;

	int Status = TM_STATUS_OK;

	//	放在最前面定义这些变量，否则如果PyramidS和SearchIndex分配失败，是无法访问到这些变量的
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	unsigned short *NSRT_List = NULL;									//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;													//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));											//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	StartEnd *SearchIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));									//	每层的搜索角度的范围
	if ((PyramidS == NULL) || (SearchIndex == NULL)) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	最底层的角度的搜索对应的索引范围（量化）
	for (int X = 0; X < NM.Node[0].AngleAmount; X++)
	{
		if (AngleStart_run <= NM.Node[0].Angle[X])
		{
			SearchIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].AngleAmount - 1; X >= 0; X--)
	{
		if (AngleStart_run + AngleExtent_run >= NM.Node[0].Angle[X])
		{
			SearchIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchIndex[Y].Start = (SearchIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchIndex[Y - 1].End])
			{
				SearchIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
				break;
			}
		}
	}

	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
	if (Status != TM_STATUS_OK) {
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	找到合适的起始搜索金字塔层数
	int StartLevel = -1;
	for (int Y = NumLevelsOut - 1, Flag = 0; Y >= 0; Y--)
	{
		if (Flag != 0)	break;
		for (int Z = SearchIndex[Y].Start; Z <= SearchIndex[Y].End; Z++)
		{
			int ValidW_T = PyramidS[Y].Width - NM.Node[Y].NSRT[Z].Width + 1;
			int	ValidH_T = PyramidS[Y].Height - NM.Node[Y].NSRT[Z].Height + 1;				//	对应的得分的有效大小
			if ((ValidW_T > 0) && (ValidH_T > 0))											//	旋转后的模板有可能大于原图的，所以要判断的
			{
				StartLevel = Y;
				Flag = -1;
				break;
			}
		}
		if (StartLevel != -1)	break;
	}

	if (StartLevel == -1) {
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转的角度数量是确定的
		NSRT_Amount = SearchIndex[StartLevel].End - SearchIndex[StartLevel].Start + 1;
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (SearchIndex != NULL)	free(SearchIndex);
			if (LocalMax != NULL)	free(LocalMax);
			if (TempScore != NULL)		free(TempScore);
			if (Cadidate != NULL)		free(Cadidate);
			if (CadidateT != NULL)		free(CadidateT);
			if (GradX_S != NULL)		free(GradX_S);
			if (GradY_S != NULL)		free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		for (int Z = SearchIndex[StartLevel].Start; Z <= SearchIndex[StartLevel].End; Z++)
		{
			//	为了速度，我们考虑不排序，不删除重复的点，这样结果可能有所不同
			Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Z], 1.0f, 1.0f, true, false, NSRT[Z - SearchIndex[StartLevel].Start]);
			if (Status != TM_STATUS_OK) {
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	填充对应位置的一些辅助数据，以方便后续使用
			NM.Node[StartLevel].NSRT[Z].Left = NSRT[Z - SearchIndex[StartLevel].Start].Left;
			NM.Node[StartLevel].NSRT[Z].Top = NSRT[Z - SearchIndex[StartLevel].Start].Top;
			NM.Node[StartLevel].NSRT[Z].Width = NSRT[Z - SearchIndex[StartLevel].Start].Width;
			NM.Node[StartLevel].NSRT[Z].Height = NSRT[Z - SearchIndex[StartLevel].Start].Height;
		}
	}
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点
																												//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	for (int Z = SearchIndex[StartLevel].Start; Z <= SearchIndex[StartLevel].End; Z++)							//	遍历顶层金字塔的每个角度值				
	{
		Shape_RotatedTemplate RT;
		if (NM.Pregeneration != 0)
			RT = NM.Node[StartLevel].NSRT[Z];
		else
			RT = NSRT[Z - SearchIndex[StartLevel].Start];
		//	旋转后的图肯定是比不旋转的图大的，但是注意旋转90度或者270的时候水平和垂直方向就变了，
		//	所以MaxValidW_T不能用SrcW_T - TemplateW_T + 1，MaxValidH_T同样的道理，否则大角度检测时就会出内存问题了
		if (MaxValidW_T < SrcW_T - RT.Width + 1)	MaxValidW_T = SrcW_T - RT.Width + 1;
		if (MaxValidH_T < SrcH_T - RT.Height + 1)	MaxValidH_T = SrcH_T - RT.Height + 1;
	}
	TempScore = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));										//	每个角度里得分值，实际上每个角度得分的大小都不同，但是为了避免多次分配内存的麻烦，用这个最大的来表示
	LocalMax = (float *)calloc(MaxValidW_T * MaxValidH_T, sizeof(float));
	Cadidate = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));							//	记录候选点信息，可能要重新分配内存
	CadidateT = (MatchResult *)calloc(MaxValidW_T * MaxValidH_T, sizeof(MatchResult));
	GradX_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度X信息
	GradY_S = (float *)malloc(Src->Width * Src->Height * sizeof(float));											//	保存原图的梯度Y信息
	if ((TempScore == NULL) || (Cadidate == NULL) || (GradX_S == NULL) || (CadidateT == NULL) || (GradY_S == NULL) || (LocalMax == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	第一步： 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(MinScore_run, StartLevel, NumLevelsOut, 0.95f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值
	for (int Z = SearchIndex[StartLevel].Start; Z <= SearchIndex[StartLevel].End; Z++)
	{
		Shape_RotatedTemplate RT;
		if (NM.Pregeneration != 0)
			RT = NM.Node[StartLevel].NSRT[Z];
		else
			RT = NSRT[Z - SearchIndex[StartLevel].Start];
		int ValidW_T = SrcW_T - RT.Width + 1;
		int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
		if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
		{
			//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
			Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
			if (Status != TM_STATUS_OK) {
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}

			//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其假如到候选点队列中
			int Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
			if (Status != TM_STATUS_OK) {
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}

			//	 All scores exceeding this threshold are combined into regions in the search space.In these regions, local maxima of the match metric are computed by comparing the scores ofa certain set
			//	of parameters with scores of neighboring transformation parameters.The resulting local maxima correspond to the found instances ofthe model in the coarsest discretization of

			int	CadidateAmountT = 0;
			for (int Y = 0; Y < ValidH_T; Y++)
			{
				int Index = Y * ValidW_T;
				for (int X = 0; X < ValidW_T; X++)
				{
					//	首先是局部最大值，其次还要大于最小得分
					if (TempScore[Index + X] == LocalMax[Index + X] && TempScore[Index + X] >= NewMinScore)
					{
						CadidateT[CadidateAmountT].Score = TempScore[Index + X];		//	临时的得分
						CadidateT[CadidateAmountT].AngleIndex = Z;						//	临时的角度值，大家都一样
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


	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
		//
				//
		if (SearchIndex != NULL)	free(SearchIndex);
		if (LocalMax != NULL)	free(LocalMax);
		if (TempScore != NULL)		free(TempScore);
		if (Cadidate != NULL)		free(Cadidate);
		if (CadidateT != NULL)		free(CadidateT);
		if (GradX_S != NULL)		free(GradX_S);
		if (GradY_S != NULL)		free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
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
					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1)
					{
						Flag = false;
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


	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	for (int Z = StartLevel - 1; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
		int ValidAmount = 0, SearchAngleIndex = 2;		//	如果后续发现角度有问题，可适当增加SearchAngleIndex的值		
														//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
														//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (unsigned short *)malloc(NM.Node[Z].AngleAmount * sizeof(unsigned short));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				// 
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为65535
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * sizeof(unsigned short));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int Index = Cadidate[K].AngleIndex;
				int StartIndex = TM_Max(Index * 2 - SearchAngleIndex, SearchIndex[Z].Start);
				int EndIndex = TM_Min(Index * 2 + SearchAngleIndex, SearchIndex[Z].End);
				for (int I = StartIndex; I <= EndIndex; I++)
				{
					if (NSRT_List[I] == 65535)			//	说明之前没有处理过这个角度
					{
						NSRT_List[I] = NSRT_Amount;		//	把这个位置的赋值为对应的索引
						NSRT_Amount++;					//	数量加1 
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}

			for (int I = 0; I < NM.Node[Z].AngleAmount; I++)
			{
				if (NSRT_List[I] != 65535)				//	说明这个角度需要计算旋转后的模版数据
				{
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[I], 1.0f, 1.0f, true, false, NSRT[NSRT_List[I]]);
					if (Status != TM_STATUS_OK) {
						//
						if (SearchIndex != NULL)	free(SearchIndex);
						if (LocalMax != NULL)	free(LocalMax);
						if (TempScore != NULL)		free(TempScore);
						if (Cadidate != NULL)		free(Cadidate);
						if (CadidateT != NULL)		free(CadidateT);
						if (GradX_S != NULL)		free(GradX_S);
						if (GradY_S != NULL)		free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}
					//	记录相关数据
					NM.Node[Z].NSRT[I].Left = NSRT[NSRT_List[I]].Left;
					NM.Node[Z].NSRT[I].Top = NSRT[NSRT_List[I]].Top;
					NM.Node[Z].NSRT[I].Width = NSRT[NSRT_List[I]].Width;
					NM.Node[Z].NSRT[I].Height = NSRT[NSRT_List[I]].Height;
				}
			}
		}

		//	计算该层对应的量化角度值，无需计算响应表了，因为是局部计算

		ValidAmount = 0;
		Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		if (Status != TM_STATUS_OK) {
			//
			if (SearchIndex != NULL)	free(SearchIndex);
			if (LocalMax != NULL)	free(LocalMax);
			if (TempScore != NULL)		free(TempScore);
			if (Cadidate != NULL)		free(Cadidate);
			if (CadidateT != NULL)		free(CadidateT);
			if (GradX_S != NULL)		free(GradX_S);
			if (GradY_S != NULL)		free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		float NewMinScore = TM_GetMinScore(MinScore_run, Z, NumLevelsOut, 0.95f);
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Cadidate[K].AngleIndex];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(Cadidate[K].AngleIndex * 2, NM.Node[Z].AngleAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点
			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标
			int Index = Cadidate[K].AngleIndex;
			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的
			int StartIndex = TM_Max(Index * 2 - SearchAngleIndex, SearchIndex[Z].Start);
			int EndIndex = TM_Min(Index * 2 + SearchAngleIndex, SearchIndex[Z].End);

			MatchResult MR;
			MR.AngleIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;

			for (int I = StartIndex; I <= EndIndex; I++)														//	对于每一个角度
			{
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration != 0)
					RT = NM.Node[Z].NSRT[I];
				else
					RT = NSRT[NSRT_List[I]];
				int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;
				for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界
				{
					if (Y >= 0)
					{
						StartYY = Y;
						break;
					}
				}
				for (int Y = EndY; Y >= StartY; Y--)
				{
					if ((Y + RT.Height) <= PyramidS[Z].Height)
					{
						EndYY = Y;
						break;
					}
				}
				for (int X = StartX; X <= EndX; X++)
				{
					if (X >= 0)
					{
						StartXX = X;
						break;
					}
				}
				for (int X = EndX; X >= StartX; X--)
				{
					if ((X + RT.Width) <= PyramidS[Z].Width)
					{
						EndXX = X;
						break;
					}
				}
				if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
				{

					Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, I, 0, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);

					//Status = TM_Shape_UpdateLocalMaxInfo(PyramidS[Z], RT, I, 0, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR);
					if (Status != TM_STATUS_OK) {
						//
						if (SearchIndex != NULL)	free(SearchIndex);
						if (LocalMax != NULL)	free(LocalMax);
						if (TempScore != NULL)		free(TempScore);
						if (Cadidate != NULL)		free(Cadidate);
						if (CadidateT != NULL)		free(CadidateT);
						if (GradX_S != NULL)		free(GradX_S);
						if (GradY_S != NULL)		free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}
				}
			}
			//	最大值的得分大于要求的最小的得分值，将其假如到候选队列中
			if (MR.Score > NewMinScore)																					//	如果这个候选点的最大值大于最小得分，保留下来，同时坐标增加1
			{
				Cadidate[ValidAmount++] = MR;
			}
		}
		CadidateAmount = ValidAmount;

		//	我们在计算前根据坐标和角度信息再来进行一次筛选，进一步减少候选点
		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
					//
			if (SearchIndex != NULL)	free(SearchIndex);
			if (LocalMax != NULL)	free(LocalMax);
			if (TempScore != NULL)		free(TempScore);
			if (Cadidate != NULL)		free(Cadidate);
			if (CadidateT != NULL)		free(CadidateT);
			if (GradX_S != NULL)		free(GradX_S);
			if (GradY_S != NULL)		free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		else
		{
			int ValidAmount = 1;							//	第一个肯定是可以的
			qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
			for (int Y = 1; Y < CadidateAmount; Y++)
			{
				bool Flag = true;
				for (int X = ValidAmount - 1; X >= 0; X--)		//	因为排序了，所以这样倒序进行更能早点遇到相同的值
				{
					//	相差1以内的数据，基本可以考后续的扩展搜索范围解决
					if (TM_AbsF(Cadidate[Y].Col - Cadidate[X].Col) <= 1 && TM_AbsF(Cadidate[Y].Row - Cadidate[X].Row) <= 1)
					{
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1)
						{
							Flag = false;
							break;
						}
					}
				}
				if (Flag == true)
				{
					Cadidate[ValidAmount++] = Cadidate[Y];
				}
			}
			CadidateAmount = ValidAmount;
		}
	}


	//	处理完成后再按照重叠程度处理一次
	if (CadidateAmount > 1)
	{
		int ValidAmount = 1;
		qsort(Cadidate, CadidateAmount, sizeof Cadidate[0], &TM_ComparisonFunction);
		//	未旋转模板的有效边缘点的尺寸
		int ContoursW = NM.Contours[0].Rect.Right - NM.Contours[0].Rect.Left + 1;
		int ContoursH = NM.Contours[0].Rect.Bottom - NM.Contours[0].Rect.Top + 1;				//	未做任何旋转的模板尺寸
		for (int Y = 1; Y < CadidateAmount; Y++)
		{
			bool Flag = true;
			PointF Center1, Center2;
			float Angle1, Angle2;
			Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex];
			//	Cadidate[Y]里保存的坐标是左上角的
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			for (int X = 0; X < ValidAmount; X++)
			{
				Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				//	计算任意两个多边形的重叠面积
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, ContoursW, ContoursH, Angle1, Center2, ContoursW, ContoursH, Angle2);
				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH + ContoursW * ContoursH - OverlapArea;
				if (OverlapArea > UnionArea * MaxOverlap_run)
				{
					Flag = false;
					break;
				}
			}
			if (Flag == true)
			{
				Cadidate[ValidAmount] = Cadidate[Y];
				ValidAmount++;
			}
		}
		CadidateAmount = ValidAmount;
	}
	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;													//	如果最后得到的候选点小于需要的候选点，改变候选点的数量

	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
	}


	//SubPixel_run == true
	if (0)		//	亚像素
	{
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }

			NSRT_List = (unsigned short *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * sizeof(unsigned short));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
							//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为255，2个字节都为255，则转换为ushort类型为65535
			memset(NSRT_List, 255, NM.Node[0].AngleAmount * sizeof(unsigned short));
			NSRT_Amount = 0;
			for (int Z = 0; Z < NumMatchesResult; Z++)
			{
				int Index = Cadidate[Z].AngleIndex;
				int StartIndex = TM_Max(Index - 1, SearchIndex[0].Start);
				int EndIndex = TM_Min(Index + 1, SearchIndex[0].End);
				for (int I = StartIndex; I <= EndIndex; I++)
				{
					if (NSRT_List[I] == 65535)			//	说明之前没有处理过这个角度
					{
						NSRT_List[I] = NSRT_Amount;		//	把这个位置的赋值为对应的索引
						NSRT_Amount++;					//	数量加1 
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
							//
				if (SearchIndex != NULL)	free(SearchIndex);
				if (LocalMax != NULL)	free(LocalMax);
				if (TempScore != NULL)		free(TempScore);
				if (Cadidate != NULL)		free(Cadidate);
				if (CadidateT != NULL)		free(CadidateT);
				if (GradX_S != NULL)		free(GradX_S);
				if (GradY_S != NULL)		free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			for (int I = 0; I < NM.Node[0].AngleAmount; I++)
			{
				if (NSRT_List[I] != 65535)				//	说明这个角度需要计算旋转后的模版数据
				{
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[I], 1.0f, 1.0f, true, false, NSRT[NSRT_List[I]]);
					if (Status != TM_STATUS_OK) {
						//
						if (SearchIndex != NULL)	free(SearchIndex);
						if (LocalMax != NULL)	free(LocalMax);
						if (TempScore != NULL)		free(TempScore);
						if (Cadidate != NULL)		free(Cadidate);
						if (CadidateT != NULL)		free(CadidateT);
						if (GradX_S != NULL)		free(GradX_S);
						if (GradY_S != NULL)		free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}
					//	记录相关数据
					NM.Node[0].NSRT[I].Left = NSRT[NSRT_List[I]].Left;
					NM.Node[0].NSRT[I].Top = NSRT[NSRT_List[I]].Top;
					NM.Node[0].NSRT[I].Width = NSRT[NSRT_List[I]].Width;
					NM.Node[0].NSRT[I].Height = NSRT[NSRT_List[I]].Height;
				}
			}
		}


		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
			if ((AngleIndex - 1 >= SearchIndex[0].Start) && (AngleIndex + 1 <= SearchIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[AngleIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[AngleIndex - 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[AngleIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[AngleIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[AngleIndex - 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[AngleIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[0].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[0].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].Angle[AngleIndex - 1], NM.Node[0].Angle[AngleIndex - 0], NM.Node[0].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}

			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex]];
				}
				else
				{
					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex];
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
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}
	//	最终输出的Rol和Column是图像的中心，我们认为中心是2 * R + 1 = W以及 2 * R + 1 = H
	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float Angle = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
		float SinValue = sinf(Angle / 180.0f * TM_PI);
		float CosValue = cosf(Angle / 180.0f * TM_PI);
		float Width = TM_AbsF(SinValue) * NM.Height + TM_AbsF(CosValue) * NM.Width;
		float Height = TM_AbsF(SinValue) * NM.Width + TM_AbsF(CosValue) * NM.Height;
		Row[Y] = Row[Y] - NM.Node[0].NSRT[Cadidate[Y].AngleIndex].Top + (Height - 1) * 0.5f;			//	输出为适当的形式
		Column[Y] = Column[Y] - NM.Node[0].NSRT[Cadidate[Y].AngleIndex].Left + (Width - 1) * 0.5f;
	}
	//FreeMemory:
	if (SearchIndex != NULL)	free(SearchIndex);
	if (LocalMax != NULL)	free(LocalMax);
	if (TempScore != NULL)		free(TempScore);
	if (Cadidate != NULL)		free(Cadidate);
	if (CadidateT != NULL)		free(CadidateT);
	if (GradX_S != NULL)		free(GradX_S);
	if (GradY_S != NULL)		free(GradY_S);
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		free(PyramidS);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		free(NSRT);
	}
	if (NSRT_List != NULL)	free(NSRT_List);
	//
	this->isrunning = 0;
	return Status;
}




////back版本，相当于原来的Find_Aniso_Shape_Model_bak,roi由上层处理
int PMAlignTool::Find_Aniso_Shape_Model_bak(HBitmap *Src, int &NumMatchesResult, int &NumLevelsOut, float *Row, float *Column, float *Angle, float *ScaleR, float *ScaleC, float *Score)
{
	if (this->istraining == 1) {
		return TM_STATUS_IsTraining;
	}
	if (this->ModelID == 0) {
		return TM_STATUS_INVALIDPARAMETER;
	}
	//防冲突标志位
	this->isrunning = 1;




	NumMatchesResult = this->NumMatches_run;
	NumLevelsOut = this->NumLevels_run;




	if (Src->Stride / Src->Width != 1) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (ModelID == 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumMatchesResult < 0) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MinScore_run < 0.00f) || (MinScore_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((Greediness_run < 0.00f) || (Greediness_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if ((MaxOverlap_run < 0.00f) || (MaxOverlap_run > 1.0f)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (ScaleMin_run < 0.1f)			ScaleMin_run = 0.1f;
	if (ScaleMax_run > 10)				ScaleMax_run = 10;
	if (ScaleCMin_run < 0.1f)			ScaleCMin_run = 0.1f;
	if (ScaleCMax_run > 10)				ScaleCMax_run = 10;

	Shape_Model NM = *(Shape_Model *)ModelID;

	if (Src->Width < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	比如原图旋转90度之类的
	if (Src->Height < TM_Min(NM.Width, NM.Height)) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}
	if (NumLevelsOut > NM.NumLevels)	NumLevelsOut = NM.NumLevels;		//	不可以大于前面创建的Model的金字塔的层数
	if (NumLevelsOut == 0)				NumLevelsOut = NM.NumLevels;		//	设置为0，则自动使用ModelID里的金字塔数据

	if (AngleStart_run > NM.AngleStart + NM.AngleExtent) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度大于模型的起点加搜索范围
	if (AngleStart_run + AngleExtent_run < NM.AngleStart) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度加搜索范围小于模型的起始角度

	float AngleEnd = AngleStart_run + AngleExtent_run;
	if (AngleStart_run < NM.AngleStart)					AngleStart_run = NM.AngleStart;
	if (AngleEnd > NM.AngleStart + NM.AngleExtent)	AngleEnd = NM.AngleStart + NM.AngleExtent;
	AngleExtent_run = AngleEnd - AngleStart_run;


	if (ScaleMin_run > NM.ScaleRMax) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度大于模型的起点加搜索范围
	if (ScaleMax_run < NM.ScaleRMin) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度
	if (ScaleCMin_run > NM.ScaleCMax) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}	//	起点角度大于模型的起点加搜索范围
	if (ScaleCMax_run < NM.ScaleCMin) {
		this->isrunning = 0;
		return TM_STATUS_INVALIDPARAMETER;
	}		//	起点角度加搜索范围小于模型的起始角度

	if (ScaleMin_run < NM.ScaleRMin)					ScaleMin_run = NM.ScaleRMin;
	if (ScaleMax_run > NM.ScaleRMax)					ScaleMax_run = NM.ScaleRMax;
	if (ScaleCMin_run < NM.ScaleCMin)					ScaleCMin_run = NM.ScaleCMin;
	if (ScaleCMax_run > NM.ScaleCMax)					ScaleCMax_run = NM.ScaleCMax;

	int Status = TM_STATUS_OK;

	//	放在最前面定义这些变量，否则如果PyramidS和SearchAngleIndex分配失败，是无法访问到这些变量的
	int NSRT_Amount = 0;																	//	当前状态下的旋转模版的有效数量（Pregeneration==0时使用）
	float *TempScore = NULL, *LocalMax = NULL;
	float *GradX_S = NULL, *GradY_S = NULL;
	int *NSRT_List = NULL;																	//	用于确认某层金字塔过程中哪些角度的模型文件使用过（Pregeneration==0时使用）
	Shape_RotatedTemplate *NSRT = NULL;													//	中间过程使用到的旋转模型数据（Pregeneration==0时使用）
	MatchResult *Cadidate = NULL, *CadidateT = NULL;
	HBitmap *PyramidS = (HBitmap *)calloc(NumLevelsOut, sizeof(HBitmap));						//	最好用calloc，不然在后面的释放函数中可能存在野指针释放问题
	StartEnd *SearchAngleIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索角度的范围
	StartEnd *SearchScaleRIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围
	StartEnd *SearchScaleCIndex = (StartEnd *)calloc(NumLevelsOut, sizeof(StartEnd));			//	每层的搜索尺度的范围

	if ((PyramidS == NULL) || (SearchAngleIndex == NULL) || (SearchScaleRIndex == NULL) || (SearchScaleCIndex == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	最底层的角度的搜索对应的索引范围（量化）
	for (int X = 0; X < NM.Node[0].AngleAmount; X++)
	{
		if (AngleStart_run <= NM.Node[0].Angle[X])
		{
			SearchAngleIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].AngleAmount - 1; X >= 0; X--)
	{
		if (AngleStart_run + AngleExtent_run >= NM.Node[0].Angle[X])
		{
			SearchAngleIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchAngleIndex[Y].Start = (SearchAngleIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].AngleAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].Angle[X] <= NM.Node[Y - 1].Angle[SearchAngleIndex[Y - 1].End])
			{
				SearchAngleIndex[Y].End = TM_Min(X + 1, NM.Node[Y].AngleAmount - 1);
				break;
			}
		}
	}

	for (int X = 0; X < NM.Node[0].ScaleRAmount; X++)
	{
		if (ScaleMin_run <= NM.Node[0].ScaleR[X])
		{
			SearchScaleRIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].ScaleRAmount - 1; X >= 0; X--)
	{
		if (ScaleMax_run >= NM.Node[0].ScaleR[X])
		{
			SearchScaleRIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchScaleRIndex[Y].Start = (SearchScaleRIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].ScaleRAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].ScaleR[X] <= NM.Node[Y - 1].ScaleR[SearchScaleRIndex[Y - 1].End])
			{
				SearchScaleRIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleRAmount - 1);
				break;
			}
		}
	}

	for (int X = 0; X < NM.Node[0].ScaleCAmount; X++)
	{
		if (ScaleCMin_run <= NM.Node[0].ScaleC[X])
		{
			SearchScaleCIndex[0].Start = TM_Max(X - 1, 0);
			break;
		}
	}
	for (int X = NM.Node[0].ScaleCAmount - 1; X >= 0; X--)
	{
		if (ScaleCMax_run >= NM.Node[0].ScaleC[X])
		{
			SearchScaleCIndex[0].End = X;
			break;
		}
	}
	//	其他层对应的搜索范围
	for (int Y = 1; Y < NumLevelsOut; Y++)
	{
		SearchScaleCIndex[Y].Start = (SearchScaleCIndex[Y - 1].Start) >> 1;
		for (int X = NM.Node[Y].ScaleCAmount - 1; X >= 0; X--)
		{
			if (NM.Node[Y].ScaleC[X] <= NM.Node[Y - 1].ScaleC[SearchScaleCIndex[Y - 1].End])
			{
				SearchScaleCIndex[Y].End = TM_Min(X + 1, NM.Node[Y].ScaleCAmount - 1);
				break;
			}
		}
	}

	Status = TM_CreateGaussPyramid(*Src, PyramidS, NumLevelsOut, true);							//	创建源图像的金字塔数据
	if (Status != TM_STATUS_OK) {
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	找到合适的起始搜索金字塔层数
	int StartLevel = -1;


	for (int K = NumLevelsOut - 1, Flag = 0; K >= 0; K--)
	{
		if (Flag != 0)	break;
		for (int Z = SearchAngleIndex[K].Start; Z <= SearchAngleIndex[K].End; Z++)
		{
			for (int Y = SearchScaleRIndex[K].Start; Y <= SearchScaleRIndex[K].End; Y++)
			{
				int Index = Z * NM.Node[K].ScaleRAmount * NM.Node[K].ScaleCAmount + Y * NM.Node[K].ScaleCAmount;
				for (int X = SearchScaleCIndex[K].Start; X <= SearchScaleCIndex[K].End; X++)
				{
					int ValidW_T = PyramidS[K].Width - NM.Node[K].NSRT[Index + X].Width + 1;
					int	ValidH_T = PyramidS[K].Height - NM.Node[K].NSRT[Index + X].Height + 1;				//	对应的得分的有效大小
					if ((ValidW_T > 0) && (ValidH_T > 0))													//	旋转后的模板有可能大于原图的，所以要判断的
					{
						StartLevel = K;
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
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	分配顶层金字塔所需的旋转模版的数据
	if (NM.Pregeneration == 0)
	{
		//	这个旋转和缩放的数量是确定的
		NSRT_Amount = (SearchAngleIndex[StartLevel].End - SearchAngleIndex[StartLevel].Start + 1) * (SearchScaleRIndex[StartLevel].End - SearchScaleRIndex[StartLevel].Start + 1) * (SearchScaleCIndex[StartLevel].End - SearchScaleCIndex[StartLevel].Start + 1);
		NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
		if (NSRT == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
			if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
			if (LocalMax != NULL)		free(LocalMax);
			if (TempScore != NULL)			free(TempScore);
			if (Cadidate != NULL)			free(Cadidate);
			if (CadidateT != NULL)			free(CadidateT);
			if (GradX_S != NULL)			free(GradX_S);
			if (GradY_S != NULL)			free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}

		for (int Z = SearchAngleIndex[StartLevel].Start, Pos = 0; Z <= SearchAngleIndex[StartLevel].End; Z++)
		{
			for (int Y = SearchScaleRIndex[StartLevel].Start; Y <= SearchScaleRIndex[StartLevel].End; Y++)
			{
				int Index = Z * NM.Node[StartLevel].ScaleRAmount * NM.Node[StartLevel].ScaleCAmount + Y * NM.Node[StartLevel].ScaleCAmount;
				for (int X = SearchScaleCIndex[StartLevel].Start; X <= SearchScaleCIndex[StartLevel].End; X++)
				{
					Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[StartLevel], NM.Node[StartLevel].Angle[Z], NM.Node[StartLevel].ScaleR[Y], NM.Node[StartLevel].ScaleC[X], true, false, NSRT[Pos]);
					if (Status != TM_STATUS_OK) {
						if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
						if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
						if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
						if (LocalMax != NULL)		free(LocalMax);
						if (TempScore != NULL)			free(TempScore);
						if (Cadidate != NULL)			free(Cadidate);
						if (CadidateT != NULL)			free(CadidateT);
						if (GradX_S != NULL)			free(GradX_S);
						if (GradY_S != NULL)			free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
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
	}
	int MaxValidW_T = 0, MaxValidH_T = 0;
	int SrcW_T = PyramidS[StartLevel].Width, SrcH_T = PyramidS[StartLevel].Height;								//	计算最顶层的得分和获取相应的候选点
																												//	因为旋转裁剪后的有效范围也许不是那么规则，所以还是遍历一下求得结果图的最大值，以方便分配内存
	for (int Z = SearchAngleIndex[StartLevel].Start, Pos = 0; Z <= SearchAngleIndex[StartLevel].End; Z++)
	{
		for (int Y = SearchScaleRIndex[StartLevel].Start; Y <= SearchScaleRIndex[StartLevel].End; Y++)
		{
			int Index = Z * NM.Node[StartLevel].ScaleRAmount * NM.Node[StartLevel].ScaleCAmount + Y * NM.Node[StartLevel].ScaleCAmount;
			for (int X = SearchScaleCIndex[StartLevel].Start; X <= SearchScaleCIndex[StartLevel].End; X++)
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
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
		this->isrunning = 0;
		return Status;
	}

	//	第一步： 计算出最顶层所有角度的模板的得分的得分值，并且将每个位置的最大得分值保留，并记录对应的角度值
	//	在寻找的角度不是满范围时，TopLevelScore中有一些数据其实是没有意义的，但是因为把他赋值为0了，也不影响使用
	TM_Edge_Sobel_Src(PyramidS[StartLevel], GradX_S, GradY_S, NM.MinContrast);

	//	得分需要相应的衰减,这里使用指数衰减方式
	float NewMinScore = TM_GetMinScore(MinScore_run, StartLevel, NumLevelsOut, 0.98f);
	int MaxCadidateAmount = MaxValidW_T * MaxValidH_T;
	int CadidateAmount = 0;
	//	遍历顶层金字塔的需要处理的每个角度值

	for (int Z = SearchAngleIndex[StartLevel].Start, Pos = 0; Z <= SearchAngleIndex[StartLevel].End; Z++)
	{
		for (int Y = SearchScaleRIndex[StartLevel].Start; Y <= SearchScaleRIndex[StartLevel].End; Y++)
		{
			int Index = Z * NM.Node[StartLevel].ScaleRAmount * NM.Node[StartLevel].ScaleCAmount + Y * NM.Node[StartLevel].ScaleCAmount;
			for (int X = SearchScaleCIndex[StartLevel].Start; X <= SearchScaleCIndex[StartLevel].End; X++)
			{
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration != 0)
					RT = NM.Node[StartLevel].NSRT[Index + X];
				else
					RT = NSRT[Pos++];
				int ValidW_T = SrcW_T - RT.Width + 1;
				int	ValidH_T = SrcH_T - RT.Height + 1;														//	对应的得分的有效大小
				if ((ValidW_T > 0) && (ValidH_T > 0))														//	旋转后的模板有可能大于原图的，所以要判断的
				{
					//	在最顶层，因为有很多个旋转后的模板需要计算，还是直接利用计算好的响应图速度要快一些，因为确实有很多重复计算
					Status = TM_Shape_MatchTemplate_Greed(PyramidS[StartLevel], RT, GradX_S, GradY_S, NM.Metric, NewMinScore, Greediness_run, TempScore);	//	计算带蒙版的全图模板匹配,保存在TempScore的前ValidW * ValidH字节里
					if (Status != TM_STATUS_OK) {
						if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
						if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
						if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
						if (LocalMax != NULL)		free(LocalMax);
						if (TempScore != NULL)			free(TempScore);
						if (Cadidate != NULL)			free(Cadidate);
						if (CadidateT != NULL)			free(CadidateT);
						if (GradX_S != NULL)			free(GradX_S);
						if (GradY_S != NULL)			free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}

					//	初步统计下这个角度可能的候选点信息,即只要大于最小得分即认为是候选点，并将其假如到候选点队列中			
					Status = TM_MaxFilter5X5_F(TempScore, LocalMax, ValidW_T, ValidH_T);
					if (Status != TM_STATUS_OK) {
						if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
						if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
						if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
						if (LocalMax != NULL)		free(LocalMax);
						if (TempScore != NULL)			free(TempScore);
						if (Cadidate != NULL)			free(Cadidate);
						if (CadidateT != NULL)			free(CadidateT);
						if (GradX_S != NULL)			free(GradX_S);
						if (GradY_S != NULL)			free(GradY_S);
						if (PyramidS != NULL)
						{
							TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
							free(PyramidS);
						}
						if (NSRT != NULL)
						{
							for (int Z = 0; Z < NSRT_Amount; Z++)
							{
								if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
								if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
								if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
								if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
							}
							free(NSRT);
						}
						if (NSRT_List != NULL)	free(NSRT_List);
						//
						this->isrunning = 0;
						return Status;
					}

					int CadidateAmountT = 0;
					for (int YY = 0; YY < ValidH_T; YY++)
					{
						int Index = YY * ValidW_T;
						for (int XX = 0; XX < ValidW_T; XX++)
						{
							if (TempScore[Index + XX] > NewMinScore && TempScore[Index + XX] == LocalMax[Index + XX])
							{
								CadidateT[CadidateAmountT].Score = TempScore[Index + XX];		//	临时的得分
								CadidateT[CadidateAmountT].AngleIndex = Z;						//	临时的角度值，大家都一样
								CadidateT[CadidateAmountT].ScaleRIndex = Y;						//	临时的缩放值，大家都一样
								CadidateT[CadidateAmountT].ScaleCIndex = X;
								CadidateT[CadidateAmountT].Col = (float)XX;
								CadidateT[CadidateAmountT].Row = (float)YY;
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
	}


	if (CadidateAmount == 0)
	{
		NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
		//
		if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
		if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
		if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
		if (LocalMax != NULL)		free(LocalMax);
		if (TempScore != NULL)			free(TempScore);
		if (Cadidate != NULL)			free(Cadidate);
		if (CadidateT != NULL)			free(CadidateT);
		if (GradX_S != NULL)			free(GradX_S);
		if (GradY_S != NULL)			free(GradY_S);
		if (PyramidS != NULL)
		{
			TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
			free(PyramidS);
		}
		if (NSRT != NULL)
		{
			for (int Z = 0; Z < NSRT_Amount; Z++)
			{
				if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
				if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
				if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
				if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
			}
			free(NSRT);
		}
		if (NSRT_List != NULL)	free(NSRT_List);
		//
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
					if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleCIndex - Cadidate[X].ScaleCIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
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

	//	从金字塔最顶部留下的候选点中依次向金字塔的上层传递坐标和角度信息
	for (int Z = StartLevel - 1; Z >= 0; Z--)				//	递增到金字塔的上一层
	{
		//	如果是在查找时计算旋转模型的数据，为了减少计算的数据量，我们先统计下到底有多少个旋转角度的模型要计算，然后再分配内存,这样避免重复计算
		//	在这里释放前一层金子塔的内存，然后在重新分配更为合适大小的内存
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }
			//	分配这一层金字塔角度数量大小的列表，并初始化为65535
			NSRT_List = (int *)malloc(NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;

			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount * sizeof(int));
			NSRT_Amount = 0;
			for (int K = 0; K < CadidateAmount; K++)
			{
				int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
				int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
				int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
				int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
				int StartScaleCIndex = TM_Max(Cadidate[K].ScaleCIndex * 2 - 2, SearchScaleCIndex[Z].Start);
				int EndScaleCIndex = TM_Min(Cadidate[K].ScaleCIndex * 2 + 2, SearchScaleCIndex[Z].End);

				for (int ZZ = StartAngleIndex; ZZ <= EndAngleIndex; ZZ++)
				{
					for (int YY = StartScaleRIndex; YY <= EndScaleRIndex; YY++)
					{
						int Index = ZZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + YY * NM.Node[Z].ScaleCAmount;
						for (int XX = StartScaleCIndex; XX <= EndScaleCIndex; XX++)
						{
							if (NSRT_List[Index + XX] == -1)					//	说明之前没有处理过这个角度
							{
								NSRT_List[Index + XX] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
								NSRT_Amount++;								//	数量加1 
							}
						}
					}
				}
			}
			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			for (int ZZ = 0; ZZ < NM.Node[Z].AngleAmount; ZZ++)
			{
				for (int YY = 0; YY < NM.Node[Z].ScaleRAmount; YY++)
				{
					int Index = ZZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + YY * NM.Node[Z].ScaleCAmount;
					for (int XX = 0; XX < NM.Node[Z].ScaleCAmount; XX++)
					{
						if (NSRT_List[Index + XX] != -1)								//	说明这个角度需要计算旋转后的模版数据
						{
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[Z], NM.Node[Z].Angle[ZZ], NM.Node[Z].ScaleR[YY], NM.Node[Z].ScaleC[XX], true, false, NSRT[NSRT_List[Index + XX]]);
							if (Status != TM_STATUS_OK) {
								//
								if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
								if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
								if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
								if (LocalMax != NULL)		free(LocalMax);
								if (TempScore != NULL)			free(TempScore);
								if (Cadidate != NULL)			free(Cadidate);
								if (CadidateT != NULL)			free(CadidateT);
								if (GradX_S != NULL)			free(GradX_S);
								if (GradY_S != NULL)			free(GradY_S);
								if (PyramidS != NULL)
								{
									TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
									free(PyramidS);
								}
								if (NSRT != NULL)
								{
									for (int Z = 0; Z < NSRT_Amount; Z++)
									{
										if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
										if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
										if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
										if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
									}
									free(NSRT);
								}
								if (NSRT_List != NULL)	free(NSRT_List);
								//
								this->isrunning = 0;
								return Status;

							}				//	记录相关数据
							NM.Node[Z].NSRT[Index + XX].Left = NSRT[NSRT_List[Index + XX]].Left;
							NM.Node[Z].NSRT[Index + XX].Top = NSRT[NSRT_List[Index + XX]].Top;
							NM.Node[Z].NSRT[Index + XX].Width = NSRT[NSRT_List[Index + XX]].Width;
							NM.Node[Z].NSRT[Index + XX].Height = NSRT[NSRT_List[Index + XX]].Height;
						}
					}
				}
			}
		}
		////	计算该层对应的量化角度值，无需计算响应表了，因为是局部计算


		Status = TM_Edge_Sobel_Src(PyramidS[Z], GradX_S, GradY_S, NM.MinContrast);
		if (Status != TM_STATUS_OK) {
			//
			if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
			if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
			if (LocalMax != NULL)		free(LocalMax);
			if (TempScore != NULL)			free(TempScore);
			if (Cadidate != NULL)			free(Cadidate);
			if (CadidateT != NULL)			free(CadidateT);
			if (GradX_S != NULL)			free(GradX_S);
			if (GradY_S != NULL)			free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
			this->isrunning = 0;
			return Status;
		}
		float NewMinScore = TM_GetMinScore(MinScore_run, Z, NumLevelsOut, 0.98f);
		int ValidAmount = 0;
		for (int K = 0; K < CadidateAmount; K++)																//	对每一个候选点进行计算
		{

			//int L0, L1, T0, T1;
			//TM_Shape_GetPos(NM.Contours[Z + 1], NM.Node[Z + 1].Angle[Cadidate[K].AngleIndex], NM.Node[Z + 1].Scale[Cadidate[K].ScaleRIndex], L0,T0);
			//TM_Shape_GetPos(NM.Contours[Z], NM.Node[Z].Angle[Cadidate[K].AngleIndex * 2], NM.Node[Z].Scale[Cadidate[K].ScaleRIndex * 2], L1, T1);
			int Index = Cadidate[K].AngleIndex * NM.Node[Z + 1].ScaleRAmount * NM.Node[Z + 1].ScaleCAmount + Cadidate[K].ScaleRIndex * NM.Node[Z + 1].ScaleCAmount + Cadidate[K].ScaleCIndex;
			//	上一层候选点对应的旋转模板，注意在Pregeneration==0时，经过前面的计算，NM.Node[Z + 1].NSRT和NM.Node[Z].NSRT的普通数据都有了（除了那几个指针外的数据）
			Shape_RotatedTemplate QR0 = NM.Node[Z + 1].NSRT[Index];
			//	这一层对应位置的旋转模板，注意这个要和创建模型时的关系对应上
			int PosZ = TM_ClampI(Cadidate[K].AngleIndex * 2, SearchAngleIndex[Z].Start, SearchAngleIndex[Z].End);
			int PosY = TM_ClampI(Cadidate[K].ScaleRIndex * 2, SearchScaleRIndex[Z].Start, SearchScaleRIndex[Z].End);
			int PosX = TM_ClampI(Cadidate[K].ScaleCIndex * 2, SearchScaleCIndex[Z].Start, SearchScaleCIndex[Z].End);

			Shape_RotatedTemplate QR1 = NM.Node[Z].NSRT[TM_Min(PosZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + PosY * NM.Node[Z].ScaleCAmount + PosX, NM.Node[Z].AngleAmount * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount)];
			//	要用上一层的坐标减去上一层的偏移量 然后乘以2， 在加上当前层的偏移量，才为当前层的取样点
			//	如果直接用Cadidate[K].Col * 2的方式，可能存在误差，因为对于一些有复杂边界的图像，上限两层的
			//	边缘点信息不一定正好是2倍的坐标关系，下一层的的边缘有效宽度也不一定是上一层的1/2，特别是对一些复杂的图像
			//	我们选用了8*8大小的领域来计算相速度，并从其中选择最大的得分值作为下一层的候选点

			//int SubX = 3, AddX = 4, SubY = 3, AddY = 4;
			int SubX = 2, AddX = 2, SubY = 2, AddY = 2;
			int StartX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f - SubX);
			int EndX = (int)((Cadidate[K].Col - QR0.Left) * 2 + QR1.Left + 0.4999999f + AddX);
			int StartY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f - SubY);
			int	EndY = (int)((Cadidate[K].Row - QR0.Top) * 2 + QR1.Top + 0.4999999f + AddY);
			//	这里可以不用使用亚像素的角度和位置坐标

			//	默认情况下，上一层的搜索角度范围，至少应该是下一层的步长的2倍，一前一后
			//	从TM_Create_Quan_Shape_Model_NoMask函数的里的角度分配可以看到，这样直接乘以2然后在左右加减SearchAngleIndex，是正好对称的

			int StartAngleIndex = TM_Max(Cadidate[K].AngleIndex * 2 - 2, SearchAngleIndex[Z].Start);
			int EndAngleIndex = TM_Min(Cadidate[K].AngleIndex * 2 + 2, SearchAngleIndex[Z].End);
			int StartScaleRIndex = TM_Max(Cadidate[K].ScaleRIndex * 2 - 2, SearchScaleRIndex[Z].Start);
			int EndScaleRIndex = TM_Min(Cadidate[K].ScaleRIndex * 2 + 2, SearchScaleRIndex[Z].End);
			int StartScaleCIndex = TM_Max(Cadidate[K].ScaleCIndex * 2 - 2, SearchScaleCIndex[Z].Start);
			int EndScaleCIndex = TM_Min(Cadidate[K].ScaleCIndex * 2 + 2, SearchScaleCIndex[Z].End);

			MatchResult MR;
			MR.AngleIndex = MR.ScaleRIndex = MR.ScaleCIndex = 0;
			MR.Col = MR.Row = MR.Score = 0.0f;

			//	求所有角度范围和尺度范围内的最佳得分信息


			for (int ZZ = StartAngleIndex; ZZ <= EndAngleIndex; ZZ++)
			{
				for (int YY = StartScaleRIndex; YY <= EndScaleRIndex; YY++)
				{
					int Index = ZZ * NM.Node[Z].ScaleRAmount * NM.Node[Z].ScaleCAmount + YY * NM.Node[Z].ScaleCAmount;
					for (int XX = StartScaleCIndex; XX <= EndScaleCIndex; XX++)
					{
						Shape_RotatedTemplate RT;
						if (NM.Pregeneration != 0)
							RT = NM.Node[Z].NSRT[Index + XX];
						else
							RT = NSRT[NSRT_List[Index + XX]];

						int StartXX = -1, StartYY = -1, EndXX = -1, EndYY = -1;

						for (int Y = StartY; Y <= EndY; Y++)															//	计算合适的取样区域，注意由于每个角度的模板大小不同，所以要注意边缘不能越界
						{
							if (Y >= 0)
							{
								StartYY = Y;
								break;
							}
						}
						for (int Y = EndY; Y >= StartY; Y--)
						{
							if ((Y + RT.Height) <= PyramidS[Z].Height)
							{
								EndYY = Y;
								break;
							}
						}
						for (int X = StartX; X <= EndX; X++)
						{
							if (X >= 0)
							{
								StartXX = X;
								break;
							}
						}
						for (int X = EndX; X >= StartX; X--)
						{
							if ((X + RT.Width) <= PyramidS[Z].Width)
							{
								EndXX = X;
								break;
							}
						}
						if ((StartXX != -1) && (StartYY != -1) && (EndXX != -1) && (EndYY != -1))								//	只有他们都取得了有效的参数时，才能够执行后续的计算
						{
							Status = TM_Shape_UpdateLocalMaxInfo_Greed(PyramidS[Z], RT, ZZ, YY, XX, StartXX, StartYY, EndXX, EndYY, GradX_S, GradY_S, NM.Metric, MR.Score, Greediness_run, MR);
							if (Status != TM_STATUS_OK) {
								//
								if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
								if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
								if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
								if (LocalMax != NULL)		free(LocalMax);
								if (TempScore != NULL)			free(TempScore);
								if (Cadidate != NULL)			free(Cadidate);
								if (CadidateT != NULL)			free(CadidateT);
								if (GradX_S != NULL)			free(GradX_S);
								if (GradY_S != NULL)			free(GradY_S);
								if (PyramidS != NULL)
								{
									TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
									free(PyramidS);
								}
								if (NSRT != NULL)
								{
									for (int Z = 0; Z < NSRT_Amount; Z++)
									{
										if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
										if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
										if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
										if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
									}
									free(NSRT);
								}
								if (NSRT_List != NULL)	free(NSRT_List);
								//
								this->isrunning = 0;
								return Status;
							}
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

		if (CadidateAmount == 0)
		{
			NumMatchesResult = 0;									//	注意赋值，不然可能返回的NumMatches是个随机数或者原始值
			//
			//
			if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
			if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
			if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
			if (LocalMax != NULL)		free(LocalMax);
			if (TempScore != NULL)			free(TempScore);
			if (Cadidate != NULL)			free(Cadidate);
			if (CadidateT != NULL)			free(CadidateT);
			if (GradX_S != NULL)			free(GradX_S);
			if (GradY_S != NULL)			free(GradY_S);
			if (PyramidS != NULL)
			{
				TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
				free(PyramidS);
			}
			if (NSRT != NULL)
			{
				for (int Z = 0; Z < NSRT_Amount; Z++)
				{
					if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
					if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
					if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
					if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
				}
				free(NSRT);
			}
			if (NSRT_List != NULL)	free(NSRT_List);
			//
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
						if (TM_Abs(Cadidate[Y].AngleIndex - Cadidate[X].AngleIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleCIndex - Cadidate[X].ScaleCIndex) <= 1 && TM_Abs(Cadidate[Y].ScaleRIndex - Cadidate[X].ScaleRIndex) <= 1)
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

	//	处理完成后再按照重叠程度处理一次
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
			Shape_RotatedTemplate RT0 = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex];
			//	Cadidate[Y]里保存的坐标是左上角的， 加上尺寸的一半得到中心
			Center1.X = Cadidate[Y].Col + RT0.Width * 0.5f;
			Center1.Y = Cadidate[Y].Row + RT0.Height * 0.5f;
			float Angle1 = -NM.Node[0].Angle[Cadidate[Y].AngleIndex] * TM_PI / 180.0f;			//	在TM_GetOverlapRectangleArea函数里用的是顺时针的角度（TM_GetRotatePoint），所以这里要用个负号
			float ScaleR1 = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
			float ScaleC1 = NM.Node[0].ScaleC[Cadidate[Y].ScaleCIndex];
			for (int X = 0; X < ValidAmountT; X++)
			{
				PointF Center2;
				Shape_RotatedTemplate RT1 = NM.Node[0].NSRT[Cadidate[X].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[X].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[X].ScaleCIndex];
				Center2.X = Cadidate[X].Col + RT1.Width * 0.5f;
				Center2.Y = Cadidate[X].Row + RT1.Height * 0.5f;
				float Angle2 = -NM.Node[0].Angle[Cadidate[X].AngleIndex] * TM_PI / 180.0f;
				float ScaleR2 = NM.Node[0].ScaleR[Cadidate[X].ScaleRIndex];
				float ScaleC2 = NM.Node[0].ScaleC[Cadidate[X].ScaleCIndex];

				//	计算任意两个多边形的重叠面积
				//	这里是做了简化的，没有用最小外接矩形啦计算重叠度，而是假定每个旋转后的区域的外接矩形就是0度时的有效区域的外接矩形旋转一定角度得到的、
				//	注意这里要乘以缩放的值，即认为最小外接矩形也是直接缩放的
				float OverlapArea = TM_GetOverlapRectangleArea(Center1, (int)(ContoursW * ScaleC1), (int)(ContoursH * ScaleR1), Angle1, Center2, (int)(ContoursW * ScaleC2), (int)(ContoursH * ScaleR2), Angle2);
				//	IOU即交并比，也就是两个多边形的交集面积除以并集面积。
				float UnionArea = ContoursW * ContoursH * ScaleC1 * ScaleR1 + ContoursW * ContoursH * ScaleC2 * ScaleR2 - OverlapArea;
				if (OverlapArea > UnionArea * MaxOverlap_run)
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

	if (NumMatchesResult == 0)	NumMatchesResult = CadidateAmount;			//	如果输入的目标数为0，则返回实际找到的目标
	if (CadidateAmount < NumMatchesResult)	NumMatchesResult = CadidateAmount;


	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		Row[Y] = Cadidate[Y].Row;											//	输出为适当的形式
		Column[Y] = Cadidate[Y].Col;
		Score[Y] = Cadidate[Y].Score;
		Angle[Y] = NM.Node[0].Angle[Cadidate[Y].AngleIndex];
		ScaleR[Y] = NM.Node[0].ScaleR[Cadidate[Y].ScaleRIndex];
		ScaleC[Y] = NM.Node[0].ScaleC[Cadidate[Y].ScaleCIndex];
	}


	//SubPixel_run == true
	if (0)		//	亚像素
	{
		if (NM.Pregeneration == 0)
		{
			if (NSRT != NULL)
			{
				for (int K = 0; K < NSRT_Amount; K++)
				{
					if (NSRT[K].PosX != NULL) { free(NSRT[K].PosX);			NSRT[K].PosX = NULL; }
					if (NSRT[K].PosY != NULL) { free(NSRT[K].PosY);			NSRT[K].PosY = NULL; }
					if (NSRT[K].GradientX != NULL) { free(NSRT[K].GradientX);		NSRT[K].GradientX = NULL; }
					if (NSRT[K].GradientY != NULL) { free(NSRT[K].GradientY);		NSRT[K].GradientY = NULL; }
				}
				free(NSRT);		NSRT = NULL;
			}
			if (NSRT_List != NULL) { free(NSRT_List);	NSRT_List = NULL; }

			NSRT_List = (int *)malloc(NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount * sizeof(int));
			if (NSRT_List == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}
			//	初始化为-1， 4个字节都为255，则转换为int类型为-1
			memset(NSRT_List, 255, NM.Node[0].AngleAmount * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount * sizeof(int));

			NSRT_Amount = 0;

			for (int Y = 0; Y < NumMatchesResult; Y++)
			{
				int OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
				int AngleIndex = Cadidate[Y].AngleIndex, ScaleRIndex = Cadidate[Y].ScaleRIndex, ScaleCIndex = Cadidate[Y].ScaleCIndex;
				if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
				{
					for (int X = -1; X <= 1; X++)
					{
						int Index = (AngleIndex + X) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + ScaleRIndex * NM.Node[0].ScaleCAmount + ScaleCIndex;
						if (NSRT_List[Index] == -1)
						{
							NSRT_List[Index] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
				if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
				{
					for (int X = -1; X <= 1; X++)
					{
						int Index = AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (ScaleRIndex + X) * NM.Node[0].ScaleCAmount + ScaleCIndex;
						if (NSRT_List[Index] == -1)
						{
							NSRT_List[Index] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}

				if ((ScaleCIndex - 1 >= SearchScaleCIndex[0].Start) && (ScaleCIndex + 1 <= SearchScaleCIndex[0].End))
				{
					for (int X = -1; X <= 1; X++)
					{
						int Index = AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + ScaleRIndex * NM.Node[0].ScaleCAmount + ScaleCIndex + X;
						if (NSRT_List[Index] == -1)
						{
							NSRT_List[Index] = NSRT_Amount;			//	把这个位置的赋值为对应的索引
							NSRT_Amount++;								//	数量加1 
						}
					}
				}
			}

			NSRT = (Shape_RotatedTemplate *)calloc(NSRT_Amount, sizeof(Shape_RotatedTemplate));
			if (NSRT == NULL) {
				Status = TM_STATUS_OUTOFMEMORY;
				//
				if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
				if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
				if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
				if (LocalMax != NULL)		free(LocalMax);
				if (TempScore != NULL)			free(TempScore);
				if (Cadidate != NULL)			free(Cadidate);
				if (CadidateT != NULL)			free(CadidateT);
				if (GradX_S != NULL)			free(GradX_S);
				if (GradY_S != NULL)			free(GradY_S);
				if (PyramidS != NULL)
				{
					TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
					free(PyramidS);
				}
				if (NSRT != NULL)
				{
					for (int Z = 0; Z < NSRT_Amount; Z++)
					{
						if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
						if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
						if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
						if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
					}
					free(NSRT);
				}
				if (NSRT_List != NULL)	free(NSRT_List);
				//
				this->isrunning = 0;
				return Status;
			}


			for (int ZZ = 0; ZZ < NM.Node[0].AngleAmount; ZZ++)
			{
				for (int YY = 0; YY < NM.Node[0].ScaleRAmount; YY++)
				{
					int Index = ZZ * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + YY * NM.Node[0].ScaleCAmount;
					for (int XX = 0; XX < NM.Node[0].ScaleCAmount; XX++)
					{
						if (NSRT_List[Index + XX] != -1)								//	说明这个角度需要计算旋转后的模版数据
						{
							Status = TM_GetRotateImageInfo_WithBaseInfo(NM.Contours[0], NM.Node[0].Angle[ZZ], NM.Node[0].ScaleR[YY], NM.Node[0].ScaleC[XX], true, false, NSRT[NSRT_List[Index + XX]]);
							if (Status != TM_STATUS_OK) {
								//
								if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
								if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
								if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
								if (LocalMax != NULL)		free(LocalMax);
								if (TempScore != NULL)			free(TempScore);
								if (Cadidate != NULL)			free(Cadidate);
								if (CadidateT != NULL)			free(CadidateT);
								if (GradX_S != NULL)			free(GradX_S);
								if (GradY_S != NULL)			free(GradY_S);
								if (PyramidS != NULL)
								{
									TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
									free(PyramidS);
								}
								if (NSRT != NULL)
								{
									for (int Z = 0; Z < NSRT_Amount; Z++)
									{
										if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
										if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
										if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
										if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
									}
									free(NSRT);
								}
								if (NSRT_List != NULL)	free(NSRT_List);
								//
								this->isrunning = 0;
								return Status;
							}				//	记录相关数据
							NM.Node[0].NSRT[Index + XX].Left = NSRT[NSRT_List[Index + XX]].Left;
							NM.Node[0].NSRT[Index + XX].Top = NSRT[NSRT_List[Index + XX]].Top;
							NM.Node[0].NSRT[Index + XX].Width = NSRT[NSRT_List[Index + XX]].Width;
							NM.Node[0].NSRT[Index + XX].Height = NSRT[NSRT_List[Index + XX]].Height;
						}
					}
				}
			}
		}

		for (int Y = 0; Y < NumMatchesResult; Y++)
		{
			int AngleIndex = Cadidate[Y].AngleIndex, OldCol = (int)Cadidate[Y].Col, OldRow = (int)Cadidate[Y].Row;
			if ((AngleIndex - 1 >= SearchAngleIndex[0].Start) && (AngleIndex + 1 <= SearchAngleIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex - 0) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[(AngleIndex + 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex - 0) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[(AngleIndex + 1) * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							Angle[Y] = NM.Node[0].Angle[AngleIndex - 1];
						else
							Angle[Y] = NM.Node[0].Angle[AngleIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].Angle[AngleIndex - 1], NM.Node[0].Angle[AngleIndex - 0], NM.Node[0].Angle[AngleIndex + 1], Value0, Value1, Value2, Angle[Y]);
					}
				}
			}
			int ScaleRIndex = Cadidate[Y].ScaleRIndex;
			if ((ScaleRIndex - 1 >= SearchScaleRIndex[0].Start) && (ScaleRIndex + 1 <= SearchScaleRIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex - 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 0) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex - 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 0) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + (Cadidate[Y].ScaleRIndex + 1) * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							ScaleR[Y] = NM.Node[0].ScaleR[ScaleRIndex - 1];
						else
							ScaleR[Y] = NM.Node[0].ScaleR[ScaleRIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].ScaleR[ScaleRIndex - 1], NM.Node[0].ScaleR[ScaleRIndex - 0], NM.Node[0].ScaleR[ScaleRIndex + 1], Value0, Value1, Value2, ScaleR[Y]);
					}
				}
			}

			int ScaleCIndex = Cadidate[Y].ScaleCIndex;
			if ((ScaleCIndex - 1 >= SearchScaleCIndex[0].Start) && (ScaleCIndex + 1 <= SearchScaleCIndex[0].End))
			{
				float Value0 = 0, Value1 = 0, Value2 = 0;
				int Status0 = 0, Status1 = 0, Status2 = 0;
				if (NM.Pregeneration == 0)
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex - 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 0]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 1]], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				else
				{
					Status0 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex - 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value0);
					Status1 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 0], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value1);
					Status2 = TM_Shape_CalcPointScore(PyramidS[0], NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex + 1], OldCol, OldRow, GradX_S, GradY_S, NM.Metric, Value2);
				}
				if ((Status0 == 0) && (Status1 == 0) && (Status2 == 0))		//	不同角度那个OldCol和OldRow有可能不在合理的范围内的
				{
					float Max = TM_Max(TM_Max(Value0, Value1), Value2);
					if (TM_AbsF(Value1 - Max) < 1e-10)			//	如果中间的值不是最大，说明这个是个发散的函数，不能用后续公式
					{
						if (TM_AbsF(Value0 - Max) < 1e-10)
							ScaleC[Y] = NM.Node[0].ScaleC[ScaleCIndex - 1];
						else
							ScaleC[Y] = NM.Node[0].ScaleC[ScaleCIndex + 1];
					}
					else
					{
						TM_SubPixel1D(NM.Node[0].ScaleC[ScaleCIndex - 1], NM.Node[0].ScaleC[ScaleCIndex - 0], NM.Node[0].ScaleC[ScaleCIndex + 1], Value0, Value1, Value2, ScaleC[Y]);
					}
				}
			}



			if (((OldCol - 1) >= 0) && (OldCol + 1 < Src->Width) && ((OldRow - 1) >= 0) && (OldRow + 1 < Src->Height))			//	取样点需在合理范围，否则不做变动
			{
				float NewCenterX = 0, NewCenterY = 0;
				Shape_RotatedTemplate RT;
				if (NM.Pregeneration == 0)
				{
					RT = NSRT[NSRT_List[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex]];
				}
				else
				{
					RT = NM.Node[0].NSRT[Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex];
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
				TM_SubPixel2D((float)OldCol, (float)OldRow, Value, Column[Y], Row[Y]);
			}
		}
	}

	for (int Y = 0; Y < NumMatchesResult; Y++)
	{
		float SinValue = TM_AbsF(sinf(Angle[Y] / 180.0f * TM_PI));
		float CosValue = TM_AbsF(cosf(Angle[Y] / 180.0f * TM_PI));
		//	旋转Angle角度并缩放Scale大小后的尺寸
		float Width = (SinValue * NM.Height + CosValue * NM.Width) * ScaleC[Y];
		float Height = (SinValue * NM.Width + CosValue * NM.Height) * ScaleR[Y];
		//	前面得到的Row和Column是旋转和缩放的模版有效点左上角的坐标，需要把他修改为这个模版的中心的坐标
		int NSRT_Index = Cadidate[Y].AngleIndex * NM.Node[0].ScaleRAmount * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleRIndex * NM.Node[0].ScaleCAmount + Cadidate[Y].ScaleCIndex;
		//	先减去有效点左上角坐标，得到完整的旋转和模版的左上角起点，然后在加上旋转和缩放模版的尺寸的一半，得到中心点坐标
		Row[Y] = Row[Y] - NM.Node[0].NSRT[NSRT_Index].Top + (Height - 1) * 0.5f;
		Column[Y] = Column[Y] - NM.Node[0].NSRT[NSRT_Index].Left + (Width - 1) * 0.5f;
	}

	//FreeMemory:
	if (SearchAngleIndex != NULL)	free(SearchAngleIndex);
	if (SearchScaleRIndex != NULL)	free(SearchScaleRIndex);
	if (SearchScaleCIndex != NULL)	free(SearchScaleCIndex);
	if (LocalMax != NULL)		free(LocalMax);
	if (TempScore != NULL)			free(TempScore);
	if (Cadidate != NULL)			free(Cadidate);
	if (CadidateT != NULL)			free(CadidateT);
	if (GradX_S != NULL)			free(GradX_S);
	if (GradY_S != NULL)			free(GradY_S);
	if (PyramidS != NULL)
	{
		TM_FreeGaussPyramid(PyramidS, NumLevelsOut, true);
		free(PyramidS);
	}
	if (NSRT != NULL)
	{
		for (int Z = 0; Z < NSRT_Amount; Z++)
		{
			if (NSRT[Z].PosX != NULL) { free(NSRT[Z].PosX);					NSRT[Z].PosX = NULL; }
			if (NSRT[Z].PosY != NULL) { free(NSRT[Z].PosY);					NSRT[Z].PosY = NULL; }
			if (NSRT[Z].GradientX != NULL) { free(NSRT[Z].GradientX);		NSRT[Z].GradientX = NULL; }
			if (NSRT[Z].GradientY != NULL) { free(NSRT[Z].GradientY);		NSRT[Z].GradientY = NULL; }
		}
		free(NSRT);
	}
	if (NSRT_List != NULL)	free(NSRT_List);
	//
	this->isrunning = 0;
	return Status;
}





//////////////////////////////////////////////////////////////////////////////////////train相关的私有函数





int PMAlignTool::TM_GetSubPixelPos_zytest(unsigned char *Src, unsigned char *Canny, int Width, int Height, int Stride, float *&PointX, float *&PointY, float *&Angle, int &Amount, int HighThreshold)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Canny == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_INVALIDPARAMETER;
	int Status = TM_STATUS_OK;

	PointX = NULL, PointY = NULL, Angle == NULL;		//	需要的内存变量提前声明
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned char));
	//	梯度的幅值，这里由于后续的亚像素计算需要高精度，因此需要用float类型来保存开平方的幅值
	float *Magnitude = (float *)malloc(Width * Height * sizeof(float));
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

	memcpy(Second, Src, 1);
	memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	memcpy(Second + Width + 1, Src + Width - 1, 1);
	memcpy(First, Second, Width + 2);												//	第一行和第二行一样
	memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src + Stride, Width);
	memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePM = Magnitude + Y * Width;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			memcpy(Third, Second, Width + 2);
		}
		else
		{
			memcpy(Third, Src + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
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
			if (LinePC[X] > HighThreshold) {
				Amount++;
			}
		}
	}
	//	特征点数量为0，返回错误代码，这个也就没法继续去匹配了
	if (Amount == 0)
	{
		Status = TM_STATUS_SM_NOTENOUGHFEATURES;
		//
		if (RowCopy != NULL)	std::free(RowCopy);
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
			if (LinePC[X] > HighThreshold)
			{
				int Top = Y - 1 >= 0 ? Y - 1 : Y;
				int Bottom = Y + 1 < Height ? Y + 1 : Y;
				int Left = X - 1 >= 0 ? X - 1 : X;
				int Right = X + 1 < Width ? X + 1 : X;
				NeighbourMag[0] = Magnitude[Top * Width + Left];
				NeighbourMag[1] = Magnitude[Top * Width + X];
				NeighbourMag[2] = Magnitude[Top * Width + Right];
				NeighbourMag[3] = Magnitude[Y * Width + Left];
				NeighbourMag[4] = Magnitude[Y * Width + X];
				NeighbourMag[5] = Magnitude[Y * Width + Right];
				NeighbourMag[6] = Magnitude[Bottom * Width + Left];
				NeighbourMag[7] = Magnitude[Bottom * Width + X];
				NeighbourMag[8] = Magnitude[Bottom * Width + Right];
				TM_Get2ndFacetModelIn3x3(NeighbourMag, Temp);

				// Hessian eigen vector 
				float Eigvec[2][2], Eigval[2];
				TM_Eigenvals(Temp, Eigval, Eigvec);
				float T = 0.0f, Ny = Eigvec[0][0], Nx = Eigvec[0][1];
				if (Eigval[0] < 0.0f)
				{
					float Rx = Temp[1], Ry = Temp[2], Rxy = Temp[4], Rxx = Temp[3] * 2.0f, Ryy = Temp[5] * 2.0f;
					T = -(Rx * Nx + Ry * Ny) / (Rxx * Nx * Nx + 2.0f * Rxy * Nx * Ny + Ryy * Ny * Ny);
				}
				float Px = Nx * T, Py = Ny * T;
				//	保存向量的坐标和角度
				Angle[Index] = TM_Atan2(Nx, -Ny);		//	这里的Nx,Ny源代码是写反了的		vector2angle(ny, nx);
				PointX[Index] = (float)X;
				PointY[Index] = (float)Y;
				if (TM_AbsF(Px) <= 0.5f && TM_AbsF(Py) <= 0.5f)
				{
					PointX[Index] += Px;
					PointY[Index] += Py;
				}
				Index++;
			}
		}
	}
	//FreeMemory:
	if (RowCopy != NULL)	std::free(RowCopy);
	if (Magnitude != NULL)	std::free(Magnitude);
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
			if (NewPosX != NULL)		std::free(NewPosX);
			if (NewPosY != NULL)		std::free(NewPosY);
			if (NewAngle != NULL)		std::free(NewAngle);
		}
		bool First_Select = true;
		int CurrentIndex = 0, Index = 0;
		float Distance = (float)Amount / Num_Features;    // + 1(zy:加1干吗)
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
		if (NewPosX != NULL)	std::free(NewPosX);
		if (NewPosY != NULL)		std::free(NewPosY);
		if (NewAngle != NULL)		std::free(NewAngle);
	}
	return Status;
}








//	获取自动角度的值，原理是旋转最长边的变化像素为1个像素
float  PMAlignTool::TM_GetAutoAngleStep(HBitmap Template)
{
	float Radius = sqrtf(Template.Width * Template.Width + Template.Height * Template.Height + 0.0f) / 2;
	return 1.0f / Radius;			//	1.0 / (2 * PI * Radius) * 2 * PI  ---->  1 / 周长 * (一周长对应的弧度)
}




//	按照Halcon的规则校正最顶层的角度参数，经过测试：
//	AngleStart = -3.14,	AngleExtent = 6.2,	AngleStep = 0.1,结果完全一致
//	AngleStart = -3,	AngleExtent = 5,	AngleStep = 0.015,结果完全一致
//	AngleStart = 0.2,	AngleExtent =1.23,	AngleStep = 0.0164,结果完全一致
void PMAlignTool::TM_CorrectAngle(float &AngleStart, float &AngleExtent, float &AngleStep)
{
	float OldAngleStep = AngleStep, OldAngleStart = AngleStart;

	//	If AngleExtent is not an integer multiple of AngleStep, AngleStep is modified accordingly. 
	int N = (int)roundf(AngleExtent / AngleStep);	//	四舍五入
	if (TM_AbsF(AngleExtent - AngleStep * N) > TM_EPS)		//	不能被整除，注意要取绝对值	
	{
		AngleStep = AngleExtent / N;					//	角度重新计算
	}
	//	 If there is no positive integer value n such that AngleStart plus n times AngleStep is exactly 0.0, AngleStart is decreased by up to AngleStep and AngleExtent is increased by AngleStep.
	int T = (int)(-AngleStart / AngleStep);
	if (TM_AbsF(AngleStart + AngleStep * T) > TM_EPS)		//	如果找不到一个整数（不一定是正整数）是的AngleStart加上整数*AngleStep达到0，则适当修正AngleStep和AngleExtent
	{
		if (AngleStart < 0)
			AngleStart = -AngleStep * (T + 1);			//	减小
		else
			AngleStart = -AngleStep * T;
		AngleExtent += AngleStep;						//	同时为了保证搜索范围，这个AngleExtent必须同步增加一个步长
	}

	//	如果最终得到的搜索范围大余2PI，就限制为2PI，然后重新计算角度，此时也正好覆盖了所有的角度
	if (AngleExtent > 360)
	{
		AngleExtent = 360;
		AngleStep = OldAngleStep;
		AngleStart = OldAngleStart;							//	复原原始的数据
		int N = (int)roundf(AngleExtent / AngleStep);
		if (TM_AbsF(AngleExtent - AngleStep * N) > TM_EPS)		//	不能被整除，注意要取绝对值	
		{
			AngleStep = AngleExtent / N;					//	角度重新计算
		}
		int T = (int)(-AngleStart / AngleStep);
		if (TM_AbsF(AngleStart + AngleStep * T) > TM_EPS)		//	如果找不到一个整数（不一定是正整数）是的AngleStart加上整数*AngleStep达到0，则适当修正AngleStep和AngleExtent
		{
			if (AngleStart < 0)
				AngleStart = -AngleStep * (T + 1);			//	减小
			else
				AngleStart = -AngleStep * T;				//	注意这里就不用修改AngleExtent了，否则又陷入了死循环
		}
	}
}







/// <summary>
/// 图像的高斯模糊算法，实际上是基于Deriche滤波器的高斯优化。
int PMAlignTool::TM_GaussBlur(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, float Radius)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))					return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0) || (Radius <= 0))		return TM_STATUS_INVALIDPARAMETER;
	if (Radius <= 0.0f)										return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)										return TM_STATUS_NOTSUPPORTED;
	int Status = TM_STATUS_OK;

	const float Sigma = Radius < 0.01f ? 0.01f : Radius;		//	计算相关的系数
	const float Alpha = 1.695f / Sigma;
	const float Exp_MiunsAlpha = expf(-Alpha);
	const float Exp_Miuns2Alpha = expf(-2.0f * Alpha);
	const float K = (1.0f - Exp_MiunsAlpha) * (1.0f - Exp_MiunsAlpha) / (1.0f + 2.0f * Alpha * Exp_MiunsAlpha - Exp_Miuns2Alpha);
	const float A1 = K;
	const float A2 = K * (Alpha - 1.0f) * Exp_MiunsAlpha;
	const float A3 = K * (Alpha + 1.0f) * Exp_MiunsAlpha;
	const float A4 = -K * Exp_Miuns2Alpha;
	const float A5 = K;
	const float A6 = K * (Alpha - 1.0f) * Exp_MiunsAlpha;
	const float A7 = K * (Alpha + 1.0f) * Exp_MiunsAlpha;
	const float A8 = -K * Exp_Miuns2Alpha;
	const float B1 = -2.0f * Exp_MiunsAlpha;
	const float B2 = Exp_Miuns2Alpha;
	const float CoefF = (A1 + A2) / (1.0f + B1 + B2);
	const float CoefB = (A3 + A4) / (1.0f + B1 + B2);
	const float C1 = 1.0f;
	const float C2 = 1.0f;

	float *Hori_Buffer = (float *)malloc(Width * sizeof(float));
	float *Vert_Buffer = (float *)malloc(Height * sizeof(float));
	if ((Hori_Buffer == NULL) || (Vert_Buffer == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		if (Hori_Buffer != NULL)		std::free(Hori_Buffer);
		if (Vert_Buffer != NULL)		std::free(Vert_Buffer);
		return Status;
	}

	//	水平方向模糊
	for (int Y = 0; Y < Height; Y++)										//	处理剩下的行
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD = Dest + Y * Stride;
		float X_I_JS1 = LinePS[0], Y_I_JS1 = CoefF * X_I_JS1, Y_I_JS2 = Y_I_JS1;			//	S代表Subtract
		for (int X = 0; X < Width; X++)
		{
			float X_I_J = LinePS[X];
			float Y_I_J = A1 * X_I_J + A2 * X_I_JS1 - B1 * Y_I_JS1 - B2 * Y_I_JS2;			//	X方向前向计算
			X_I_JS1 = X_I_J;			Y_I_JS2 = Y_I_JS1;		Y_I_JS1 = Y_I_J;
			Hori_Buffer[X] = Y_I_J;
		}
		float X_I_JA1 = LinePS[Width - 1], X_I_JA2 = X_I_JA1, Y_I_JA1 = CoefB * X_I_JA1, Y_I_JA2 = Y_I_JA1;
		for (int X = Width - 1; X >= 0; X--)
		{
			float X_I_J = LinePS[X];
			float Y_I_J = A3 * X_I_JA1 + A4 * X_I_JA2 - B1 * Y_I_JA1 - B2 * Y_I_JA2;
			X_I_JA2 = X_I_JA1;	X_I_JA1 = X_I_J;	Y_I_JA2 = Y_I_JA1;	Y_I_JA1 = Y_I_J;
			LinePD[X] = Hori_Buffer[X] + Y_I_J;
		}
	}
	//	接着垂直方向模糊
	for (int X = 0; X < Width; X++)
	{
		unsigned char *LinePD = Dest + X;
		float T_IS1_J = LinePD[0];
		float Y_IS1_J = CoefF * T_IS1_J;
		float Y_IS2_J = Y_IS1_J;

		for (int Y = 0, Index = 0; Y < Height; Y++)
		{
			const float T_IJ = LinePD[0];
			const float Y_IJ = A5 * T_IJ + A6 * T_IS1_J - B1 * Y_IS1_J - B2 * Y_IS2_J;
			T_IS1_J = T_IJ;		Y_IS2_J = Y_IS1_J;		Y_IS1_J = Y_IJ;
			Vert_Buffer[Index++] = Y_IJ;
			LinePD += Stride;
		}
		LinePD = Dest + (Height - 1) * Stride + X;

		float T_IA1_J = LinePD[0];
		float T_IA2_J = T_IA1_J;
		float Y_IA1_J = CoefB * T_IA1_J;
		float Y_IA2_J = Y_IA1_J;

		for (int Y = Height - 1, Index = Height - 1; Y >= 0; Y--)
		{int PMAlignTool::TM_GetPyramidRect(cv::Rect roi_comparetodilate, int Level, cv::Rect & recttemp) {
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
			const float Y_IJ = A7 * T_IA1_J + A8 * T_IA2_J - B1 * Y_IA1_J - B2 * Y_IA2_J;
			T_IA2_J = T_IA1_J;		T_IA1_J = LinePD[0];
			Y_IA2_J = Y_IA1_J;		Y_IA1_J = Y_IJ;
			LinePD[0] = Vert_Buffer[Index--] + Y_IJ;
			LinePD -= Stride;
		}
	}

	//FreeMemory:
	if (Hori_Buffer != NULL)	std::free(Hori_Buffer);
	if (Vert_Buffer != NULL)	std::free(Vert_Buffer);
	return Status;
}






int PMAlignTool::TM_CreateGaussPyramid(HBitmap Src, HBitmap *GaussPyramid, int Level, bool KeepLowestLevel)
{
	for (int Y = 0; Y < Level; Y++)
	{
		int HBitmapW, HBitmapH;
		TM_GetPyramidSize(Src.Width, Src.Height, Y, HBitmapW, HBitmapH);				//	分配各级及高斯金字塔的内存空间
		GaussPyramid[Y].Width = HBitmapW;
		GaussPyramid[Y].Height = HBitmapH;
		GaussPyramid[Y].Stride = WIDTHBYTES(HBitmapW);
		GaussPyramid[Y].Data = NULL;
		GaussPyramid[Y].Reserved = 0;
		if ((Y != 0) || (KeepLowestLevel == false))
		{
			GaussPyramid[Y].Data = (unsigned char *)malloc(GaussPyramid[Y].Height * GaussPyramid[Y].Stride * sizeof(unsigned char));
			if (GaussPyramid[Y].Data == NULL)
			{
				TM_FreeGaussPyramid(GaussPyramid, Level, KeepLowestLevel);
				return TM_STATUS_OUTOFMEMORY;
			}
		}

	}
	if (KeepLowestLevel == true)
	{
		//	如果直接用底层的数据，则把指针赋值为底层数据，同时注意修改Stride数据，因为有可能底层数是图像裸数据（未进行四字节对齐）
		GaussPyramid[0].Data = Src.Data;
		GaussPyramid[0].Stride = Src.Stride;
	}
	else
	{
		//	如果用户传递的图像数据不符合BMP规范，则必须分行拷贝，否则最底层的金字塔数据就会出现错位和混乱  2022.9.13修改
		for (int Y = 0; Y < Src.Height; Y++)
		{
			memcpy((unsigned char *)GaussPyramid[0].Data + Y * GaussPyramid[0].Stride, Src.Data + Y * Src.Stride, Src.Width);
		}
		//memcpy((unsigned char *)GaussPyramid[0].Data, Src.Data, Src.Height * Src.Stride);
	}

	for (int Y = 1; Y < Level; Y++)		//	各级高斯金字塔
	{
		TM_DownSample(GaussPyramid[Y - 1], GaussPyramid[Y]);
	}
	return TM_STATUS_OK;
}






int PMAlignTool::TM_CreateGaussResizeImage(HBitmap Src, HBitmap *ResizePyramid, int granularitySizeMax)
{
	cv::Mat Src_image(Src.Height, Src.Width, CV_8UC1, Src.Data, Src.Stride);
	int height = Src.Height;
	int width = Src.Width;
	//
	for (int Y = 0; Y < granularitySizeMax; Y++)
	{
		if (Y == 0) {
			ResizePyramid[Y].Width = Src_image.cols;
			ResizePyramid[Y].Height = Src_image.rows;
			ResizePyramid[Y].Stride = Src_image.step;
			ResizePyramid[Y].Data = (unsigned char *)malloc(Src_image.rows*Src_image.step);
			memcpy(ResizePyramid[Y].Data, Src_image.data, Src_image.rows*Src_image.step);
			ResizePyramid[Y].Reserved = 0;
		}
		else {
			//
			cv::Mat Resize_image;
			//【实现1】
			int widthtemp = width / (Y + 1)*(Y + 1);
			int heighttemp = height / (Y + 1)*(Y + 1);
			cv::resize(Src_image(cv::Rect(0,0, widthtemp, heighttemp)).clone(), Resize_image, cv::Size(width / (Y + 1), height / (Y+1)));
			
			//【实现2】
			//cv::resize(Src_image, Resize_image, cv::Size(round(1.0*width / (Y + 1)), round(1.0*height / (Y + 1))));
			
			ResizePyramid[Y].Width = Resize_image.cols;
			ResizePyramid[Y].Height = Resize_image.rows;
			ResizePyramid[Y].Stride = Resize_image.step;
			ResizePyramid[Y].Data = (unsigned char *)malloc(Resize_image.rows*Resize_image.step);
			memcpy(ResizePyramid[Y].Data, Resize_image.data, Resize_image.rows*Resize_image.step);
			ResizePyramid[Y].Reserved = 0;
		}
	}
	return TM_STATUS_OK;
}



int PMAlignTool::TM_CreateGaussResizeImage(HBitmap Src, HBitmap& ResizePyramid, int granularitySize)
{
	cv::Mat Src_image(Src.Height, Src.Width, CV_8UC1, Src.Data, Src.Stride);
	//cv::GaussianBlur(Src_image, Src_image,cv::Size(3,3),1.0,1.0);
	int height = Src.Height;
	int width = Src.Width;
	//
	if (granularitySize <= 1) {
		ResizePyramid.Width = Src_image.cols;
		ResizePyramid.Height = Src_image.rows;
		ResizePyramid.Stride = Src_image.step;
		ResizePyramid.Data = (unsigned char *)malloc(Src_image.rows*Src_image.step);
		memcpy(ResizePyramid.Data, Src_image.data, Src_image.rows*Src_image.step);
		ResizePyramid.Reserved = 0;
	}
	else {
		//
		cv::Mat Resize_image;

		////【实现1】
		int widthtemp = width / granularitySize * granularitySize;
		int heighttemp = height / granularitySize *granularitySize;
		cv::resize(Src_image(cv::Rect(0, 0, widthtemp, heighttemp)).clone(), Resize_image, cv::Size(width / granularitySize, height / granularitySize));
		
		///////【实现2】
		//cv::resize(Src_image, Resize_image, cv::Size(round(1.0*width / granularitySize), round(1.0*height / granularitySize)));
		
		//
		ResizePyramid.Width = Resize_image.cols;
		ResizePyramid.Height = Resize_image.rows;
		ResizePyramid.Stride = Resize_image.step;
		ResizePyramid.Data = (unsigned char *)malloc(Resize_image.rows*Resize_image.step);
		memcpy(ResizePyramid.Data, Resize_image.data, Resize_image.rows*Resize_image.step);
		ResizePyramid.Reserved = 0;
	}
	return TM_STATUS_OK;
}





int PMAlignTool::TM_GetResizeRect(cv::Rect roi_comparetodilate, int granularitySize, cv::Rect & recttemp) {
	//【实现1】
	int startx = roi_comparetodilate.x;
	int starty = roi_comparetodilate.y;
	int endx = roi_comparetodilate.x + roi_comparetodilate.width - 1;
	int endy = roi_comparetodilate.y + roi_comparetodilate.height - 1;
	//
	int startxnew = startx / granularitySize;
	int startynew = starty / granularitySize;
	int endxnew = endx / granularitySize;
	int endynew = endy / granularitySize;
	//
	recttemp.x = startxnew;
	recttemp.y = startynew;
	recttemp.width = endxnew - startxnew + 1;
	recttemp.height = endynew - startynew + 1;
	//
	return TM_STATUS_OK;


	////【实现2】
	//int startx = roi_comparetodilate.x;
	//int starty = roi_comparetodilate.y;
	//int endx = roi_comparetodilate.x + roi_comparetodilate.width - 1;
	//int endy = roi_comparetodilate.y + roi_comparetodilate.height - 1;
	////
	//int startxnew = 1.0*startx / granularitySize;
	//int startynew = 1.0*starty / granularitySize;
	//int endxnew = 1.0* endx / granularitySize;
	//int endynew = 1.0*endy / granularitySize;
	////
	//recttemp.x = startxnew;
	//recttemp.y = startynew;
	//recttemp.width = endxnew - startxnew + 1;
	//recttemp.height = endynew - startynew + 1;
	////
	//return TM_STATUS_OK;



	////【实现3】
	//int startx = roi_comparetodilate.x;
	//int starty = roi_comparetodilate.y;
	////
	//recttemp.x = 1.0*startx / granularitySize;;
	//recttemp.y = 1.0*starty / granularitySize;;
	//recttemp.width = round(1.0*roi_comparetodilate.width/ granularitySize);
	//recttemp.height = round(1.0*roi_comparetodilate.height / granularitySize);
	////
	//return TM_STATUS_OK;
}










/// <summary>
/// 释放高斯金字塔的数据
void PMAlignTool::TM_FreeGaussPyramid(HBitmap *GaussPyramid, int Level, bool KeepLowestLevel)
{
	if (GaussPyramid == NULL)	return;
	for (int Y = 0; Y < Level; Y++)
	{
		if ((Y != 0) || (KeepLowestLevel == false))
		{
			if (GaussPyramid[Y].Data != NULL)
			{
				std::free(GaussPyramid[Y].Data);
			}
		}
		GaussPyramid[Y].Width = 0;
		GaussPyramid[Y].Height = 0;
		GaussPyramid[Y].Stride = 0;
		GaussPyramid[Y].Data = NULL;
		GaussPyramid[Y].Reserved = 0;
	}
}




//	向下采样数据，这里采用机器视觉算法与应用一书中推荐的2*2下采样
void PMAlignTool::TM_DownSample(HBitmap Src, HBitmap Dest)
{
	int SrcW = Src.Width, SrcH = Src.Height;
	int DstW = Dest.Width, DstH = Dest.Height;
	int ValidW = SrcW >> 1, ValidH = SrcH >> 1;				//	需要在外部保证DstW > SrcW / 2， DstH > SrcH / 2
	int BlockSize = 16, Block = ValidW / BlockSize;
	__m128i Zero = _mm_setzero_si128();
	for (int Y = 0; Y < ValidH; Y++)
	{
		unsigned char *LinePD = Dest.Data + Y * Dest.Stride;
		unsigned char *LineP1 = Src.Data + Y * 2 * Src.Stride;
		unsigned char *LineP2 = LineP1 + Src.Stride;
		for (int X = 0; X < Block * BlockSize; X += BlockSize, LineP1 += BlockSize * 2, LineP2 += BlockSize * 2)
		{
			__m128i Src1 = _mm_loadu_si128((__m128i *)LineP1);
			__m128i Src2 = _mm_loadu_si128((__m128i *)LineP2);
			__m128i Src3 = _mm_loadu_si128((__m128i *)(LineP1 + 16));
			__m128i Src4 = _mm_loadu_si128((__m128i *)(LineP2 + 16));

			//	A0+B0		A1+B1		A2+B2		A3+B3		A4+B4		A5+B5		A6+B6		A7+B7
			__m128i Sum_L12 = _mm_add_epi16(_mm_cvtepu8_epi16(Src1), _mm_cvtepu8_epi16(Src2));
			//	A8+B8		A9+B9		A10+B10		A11+B11		A12+B12		A13+B13		A14+B14		A15+1B15
			__m128i Sum_H12 = _mm_add_epi16(_mm_unpackhi_epi8(Src1, Zero), _mm_unpackhi_epi8(Src2, Zero));
			//	A0+A1+B0+B1		A2+A3+B2+B3		A4+A5+B4+B5		A6+A7+B6+B7		A8+A9+B8+B9		A10+A11+B10+B11		A12+A13+B12+B13		A14+A15+B14+1B15			
			__m128i Sum12 = _mm_hadd_epi16(Sum_L12, Sum_H12);
			//	(A0+A1+B0+B1+2)/4	(A2+A3+B2+B3)/4		(A4+A5+B4+B5)/4		(A6+A7+B6+B7)/4		(A8+A9+B8+B9)/4		(A10+A11+B10+B11)/4		(A12+A13+B12+B13)/4		(A14+A15+B14+1B15)/4			
			__m128i Result12 = _mm_srli_epi16(_mm_add_epi16(Sum12, _mm_set1_epi16(2)), 2);

			__m128i Sum_L34 = _mm_add_epi16(_mm_cvtepu8_epi16(Src3), _mm_cvtepu8_epi16(Src4));
			__m128i Sum_H34 = _mm_add_epi16(_mm_unpackhi_epi8(Src3, Zero), _mm_unpackhi_epi8(Src4, Zero));
			__m128i Sum34 = _mm_hadd_epi16(Sum_L34, Sum_H34);
			__m128i Result34 = _mm_srli_epi16(_mm_add_epi16(Sum34, _mm_set1_epi16(2)), 2);

			_mm_storeu_si128((__m128i *)(LinePD + X), _mm_packus_epi16(Result12, Result34));
		}
		for (int X = Block * BlockSize; X < ValidW; X++, LineP1 += 2, LineP2 += 2)
		{
			LinePD[X] = (LineP1[0] + LineP1[1] + LineP2[0] + LineP2[1] + 2) >> 2;
		}
	}
	if (ValidW != DstW)
	{
		for (int Y = 0; Y < ValidH; Y++)
		{
			Dest.Data[Y * Dest.Stride + DstW - 1] = (Src.Data[Y * 2 * Src.Stride + SrcW - 1] + Src.Data[Y * 2 * Src.Stride + Src.Stride + SrcW - 1] + 1) >> 1;
		}
	}
	if (ValidH != DstH)
	{
		for (int X = 0; X < ValidW; X++)
		{
			Dest.Data[(DstH - 1) * Dest.Stride + X] = (Src.Data[(SrcH - 1) * Src.Stride + X * 2] + Src.Data[(SrcH - 1) * Src.Stride + X * 2 + 1] + 1) >> 1;
		}
	}
	if ((ValidW != DstW) && (ValidH != DstH))
	{
		Dest.Data[(DstH - 1) * Dest.Stride + DstW - 1] = Src.Data[(SrcH - 1) * Src.Stride + SrcW - 1];
	}
}





/// <summary>
/// 实现图像阈值效果,这个是基础函数，特别是灰度图的阈值算法，使用了SSE指令优化。
int PMAlignTool::TM_Threshold(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int Threshold)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1)											return TM_STATUS_INVALIDPARAMETER;
	Threshold = TM_ClampI(Threshold, 0, 254);

	char Index = Threshold - 128;
	int BlockSize = 16, Block = (Height * Stride) / BlockSize;

	__m128i Cmp = _mm_set1_epi8(Index);
	__m128i Sub = _mm_set1_epi8((char)128);

	for (int Y = 0; Y < Block * BlockSize; Y += BlockSize)
	{
		__m128i SrcV = _mm_loadu_si128((__m128i *)(Src + Y));
		__m128i DstV = _mm_cmpgt_epi8(_mm_sub_epi8(SrcV, Sub), Cmp);
		_mm_storeu_si128((__m128i *)(Dest + Y), DstV);
	}

	for (int Y = Block * BlockSize; Y < Height * Stride; Y++)
	{
		if (Src[Y] > Threshold)									//	PS采用的判断是Src->Data[Y >= Value
			Dest[Y] = 255;
		else
			Dest[Y] = 0;
	}
	return TM_STATUS_OK;
}





//	3*3的最大值算法，也可以用于二值图的Dilate,而且支持In-Place操作
int PMAlignTool::TM_Dilate_3x3(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))					return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return TM_STATUS_INVALIDPARAMETER;
	if ((Channel != 1) && (Channel != 3) && (Channel != 4))	return TM_STATUS_NOTSUPPORTED;

	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * Channel);
	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + (Width + 2) * Channel;
	unsigned char *Third = RowCopy + (Width + 2) * 2 * Channel;

	memcpy(Second, Src, Channel);
	memcpy(Second + Channel, Src, Width * Channel);													//	拷贝数据到中间位置
	memcpy(Second + (Width + 1) * Channel, Src + (Width - 1) * Channel, Channel);

	memcpy(First, Second, (Width + 2) * Channel);													//	第一行和第二行一样

	memcpy(Third, Src + Stride, Channel);															//	拷贝第二行数据
	memcpy(Third + Channel, Src + Stride, Width * Channel);
	memcpy(Third + (Width + 1) * Channel, Src + Stride + (Width - 1) * Channel, Channel);

	int BlockSize = 16, Block = (Width * Channel) / BlockSize;

	for (int Y = 0; Y < Height; Y++)
	{
		unsigned char *LinePS = Src + Y * Stride;
		unsigned char *LinePD = Dest + Y * Stride;
		if (Y != 0)
		{
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		if (Y == Height - 1)
		{
			memcpy(Third, Second, (Width + 2) * Channel);
		}
		else
		{
			memcpy(Third, Src + (Y + 1) * Stride, Channel);
			memcpy(Third + Channel, Src + (Y + 1) * Stride, Width * Channel);							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
			memcpy(Third + (Width + 1) * Channel, Src + (Y + 1) * Stride + (Width - 1) * Channel, Channel);
		}

		for (int X = 0; X < Block * BlockSize; X += BlockSize, LinePD += BlockSize)
		{
			__m128i P0 = _mm_loadu_si128((__m128i *)(First + X));
			__m128i P1 = _mm_loadu_si128((__m128i *)(First + X + Channel));
			__m128i P2 = _mm_loadu_si128((__m128i *)(First + X + Channel + Channel));

			__m128i P3 = _mm_loadu_si128((__m128i *)(Second + X));
			__m128i P4 = _mm_loadu_si128((__m128i *)(Second + X + Channel));
			__m128i P5 = _mm_loadu_si128((__m128i *)(Second + X + Channel + Channel));

			__m128i P6 = _mm_loadu_si128((__m128i *)(Third + X));
			__m128i P7 = _mm_loadu_si128((__m128i *)(Third + X + Channel));
			__m128i P8 = _mm_loadu_si128((__m128i *)(Third + X + Channel + Channel));

			__m128i Min0 = _mm_max_epu8(_mm_max_epu8(P0, P1), _mm_max_epu8(P2, P3));
			__m128i Min1 = _mm_max_epu8(_mm_max_epu8(P5, P6), _mm_max_epu8(P7, P8));

			_mm_storeu_si128((__m128i *)LinePD, _mm_max_epu8(P4, _mm_max_epu8(Min0, Min1)));

		}
		for (int X = Block * BlockSize; X < Width * Channel; X++, LinePD++)
		{
			unsigned char P0 = First[X];
			unsigned char P1 = First[X + Channel];
			unsigned char P2 = First[X + Channel + Channel];
			unsigned char P3 = Second[X];
			unsigned char P4 = Second[X + Channel];
			unsigned char P5 = Second[X + Channel + Channel];
			unsigned char P6 = Third[X];
			unsigned char P7 = Third[X + Channel];
			unsigned char P8 = Third[X + Channel + Channel];

			unsigned char Min0 = TM_Max(TM_Max(P0, P1), TM_Max(P2, P3));
			unsigned char Min1 = TM_Max(TM_Max(P5, P6), TM_Max(P7, P8));

			LinePD[0] = TM_Max(P4, TM_Max(Min0, Min1));
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;
}





/// 通过未旋转之前模板的有关边缘信息构建旋转Angle角度后及缩放ScaleR和ScaleC的模型的边缘信息，并记录有效的实际边界
int PMAlignTool::TM_GetRotateImageInfo_WithBaseInfo(Shape_Contours SC, float Angle, float ScaleR, float ScaleC, bool RemoveDuplicates, bool ReallocMemory, Shape_RotatedTemplate &NSRT)
{
	int Status = TM_STATUS_OK;

	Angle = TM_ModF(Angle, 360.0f);
	float SinValue = sinf(Angle / 180.0f * TM_PI);
	float CosValue = cosf(Angle / 180.0f * TM_PI);
	//	旋转后目标图像的理论尺寸（取整后的结果，和PS的一致)
	float NewWidthF = (TM_AbsF(SinValue) * SC.Height + TM_AbsF(CosValue) * SC.Width) * ScaleC;		//	缩放后的尺寸
	float NewHeightF = (TM_AbsF(SinValue) * SC.Width + TM_AbsF(CosValue) * SC.Height) * ScaleR;
	int NewWidth = (int)ceilf(NewWidthF);
	int NewHeight = (int)ceilf(NewHeightF);

	//	一定要有这一句赋值，否则后续的释放内存可能有错误
	memset(&NSRT, 0, sizeof(NSRT));
	unsigned char *Flag = NULL;
	NSRT.PointAmount = SC.PointAmount;
	NSRT.PosX = (unsigned short *)malloc(NSRT.PointAmount * sizeof(unsigned short));		//	位置信息
	NSRT.PosY = (unsigned short *)malloc(NSRT.PointAmount * sizeof(unsigned short));
	NSRT.GradientX = (float *)malloc(NSRT.PointAmount * sizeof(float));						//	梯度信息
	NSRT.GradientY = (float *)malloc(NSRT.PointAmount * sizeof(float));
	if ((NSRT.PosX == NULL) || (NSRT.PosY == NULL) || (NSRT.GradientX == NULL) || (NSRT.GradientY == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Status != TM_STATUS_OK)
		{
			if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
			if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
			if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
			if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
			NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
		}
		if (Flag != NULL)		std::free(Flag);
		return Status;
	}
	//	绕该中心点旋转
	float CenterX = SC.Width * 0.5f - 0.5f, CenterY = SC.Height * 0.5f - 0.5f;			//	这个中心点一定要减一个0.5,不然那有些结果明显有偏移
	float NewCenterX = NewWidthF * 0.5f - 0.5f, NewCenterY = NewHeightF * 0.5f - 0.5f;

	int BlockSize = 4, Block = NSRT.PointAmount / BlockSize;
	for (int Y = 0; Y < Block * BlockSize; Y += BlockSize)
	{
		__m128 SinV, CosV;
		__m128 InPosX = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(SC.PosX + Y), _mm_set1_ps(CenterX)), _mm_set1_ps(ScaleC));
		__m128 InPosY = _mm_mul_ps(_mm_sub_ps(_mm_loadu_ps(SC.PosY + Y), _mm_set1_ps(CenterY)), _mm_set1_ps(ScaleR));
		__m128 OutX = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(CosValue), InPosX), _mm_mul_ps(_mm_set1_ps(SinValue), InPosY)), _mm_set1_ps(NewCenterX));
		__m128 OutY = _mm_add_ps(_mm_add_ps(_mm_mul_ps(_mm_set1_ps(-SinValue), InPosX), _mm_mul_ps(_mm_set1_ps(CosValue), InPosY)), _mm_set1_ps(NewCenterY));
		__m128i OutXI = _mm_min_epu16(_mm_packus_epi32(_mm_cvtps_epi32(OutX), _mm_setzero_si128()), _mm_set1_epi16(NewWidth - 1));
		__m128i OutYI = _mm_min_epu16(_mm_packus_epi32(_mm_cvtps_epi32(OutY), _mm_setzero_si128()), _mm_set1_epi16(NewHeight - 1));
		_mm_storel_epi64((__m128i *)(NSRT.PosX + Y), OutXI);
		_mm_storel_epi64((__m128i *)(NSRT.PosY + Y), OutYI);
		//__m128 Theta = _mm_mul_ps(_mm_mod_ps(_mm_sub_ps(_mm_loadu_ps(SC.Angle + Y), _mm_set1_ps(Angle)), _mm_set1_ps(360.0f)), _mm_set1_ps(TM_PI / 180.0f));
		__m128 Theta = _mm_sub_ps(_mm_loadu_ps(SC.Angle + Y), _mm_set1_ps(Angle));
		Theta = _mm_mul_ps(_mm_blendv_ps(Theta, _mm_add_ps(Theta, _mm_set1_ps(360.0f)), _mm_cmple_ps(Theta, _mm_setzero_ps())), _mm_set1_ps(TM_PI / 180.0f));

		_mm_sincos_ps(Theta, &SinV, &CosV);			//	一起计算速度要快一些的
		_mm_storeu_ps(NSRT.GradientX + Y, CosV);
		_mm_storeu_ps(NSRT.GradientY + Y, SinV);
	}
	//	注意这里是按照逆时针方向旋转的
	for (int Y = Block * BlockSize; Y < NSRT.PointAmount; Y++)
	{
		float InPosX = (SC.PosX[Y] - CenterX) * ScaleC;
		float InPosY = (SC.PosY[Y] - CenterY) * ScaleR;
		//	旋转后需要偏移目标宽度的一半
		float OutX = CosValue * InPosX + SinValue * InPosY + NewCenterX;
		float OutY = -SinValue * InPosX + CosValue * InPosY + NewCenterY;
		float Theta = SC.Angle[Y] - Angle;
		if (Theta < 0)	Theta += 360;				//	因为Angle和SC.Angle[Y]我们都把他取余到了0到360度了，所以相减的范围是[-360,360],那么小于0只要加上360度就可以了
													//	Theta = TM_ModF(Theta, 360);
													//	while (Theta > 360) Theta -= 360;
													//	while (Theta < 0) Theta += 360;
		Theta = Theta / 180.0f * TM_PI;
		//	对坐标进行范围的限制
		NSRT.PosX[Y] = TM_ClampI(int(OutX + 0.499999f), 0, NewWidth - 1);
		NSRT.PosY[Y] = TM_ClampI(int(OutY + 0.499999f), 0, NewHeight - 1);
		//	因为使用归一化的梯度信息，其实就是正弦和余弦值
		NSRT.GradientX[Y] = cosf(Theta);
		NSRT.GradientY[Y] = sinf(Theta);
	}
	//	上述旋转后有可能产生坐标相同的结果，因此要去除掉那些结果的影响
	//	这个大概要增加30%的耗时，但是确实有一些重复的结果，这个不易用SSE优化
	if (RemoveDuplicates == true)
	{
		//	用于标记是否重复的一个临时数组，注意要加7再除以8，这样可以保证有足够的位来处理信息
		//	当NewWidth * NewHeight正好能被8整除时，则不会产生变化，但是其他情况都要加1，以便放置溢出
		Flag = (unsigned char *)calloc((NewWidth * NewHeight + 7) / 8, sizeof(unsigned char));
		if (Flag == NULL) {
			Status = TM_STATUS_OUTOFMEMORY;
			//
			if (Status != TM_STATUS_OK)
			{
				if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
				if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
				if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
				if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
				NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
			}
			if (Flag != NULL)	std::free(Flag);
			return Status;
		}
		int PointAmount = 0;
		for (int Y = 0; Y < NSRT.PointAmount; Y++)
		{
			int Index = NSRT.PosY[Y] * NewWidth + NSRT.PosX[Y];
			//	通过每个位的信息来确定那个索引是否存在了
			//	测试发现这样用位的方式比字节用数组还要速度快不少，可能是缓存的原因
			int BitValue = 128 >> (Index & 7);
			if ((Flag[Index >> 3] & BitValue) == 0)		//	其实大部分都是等于0的，即重复的位置还是比较少的
			{
				Flag[Index >> 3] ^= BitValue;
				NSRT.PosX[PointAmount] = NSRT.PosX[Y];
				NSRT.PosY[PointAmount] = NSRT.PosY[Y];
				NSRT.GradientX[PointAmount] = NSRT.GradientX[Y];
				NSRT.GradientY[PointAmount] = NSRT.GradientY[Y];
				PointAmount++;
			}
		}
		//	重新分配内存
		if ((ReallocMemory == true) && (NSRT.PointAmount != PointAmount))
		{
			NSRT.PointAmount = PointAmount;
			NSRT.PosX = (unsigned short *)realloc(NSRT.PosX, NSRT.PointAmount * sizeof(unsigned short));
			NSRT.PosY = (unsigned short *)realloc(NSRT.PosY, NSRT.PointAmount * sizeof(unsigned short));
			NSRT.GradientX = (float *)realloc(NSRT.GradientX, NSRT.PointAmount * sizeof(float));
			NSRT.GradientY = (float *)realloc(NSRT.GradientY, NSRT.PointAmount * sizeof(float));
			if ((NSRT.PosX == NULL) || (NSRT.PosY == NULL) || (NSRT.GradientX == NULL) || (NSRT.GradientY == NULL))
			{
				{
					Status = TM_STATUS_OUTOFMEMORY;
					//
					if (Status != TM_STATUS_OK)
					{
						if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
						if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
						if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
						if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
						NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
					}
					if (Flag != NULL)		std::free(Flag);
					return Status;
				}
			}
		}
		else
		{
			NSRT.PointAmount = PointAmount;
		}
	}

	//	寻找有效边缘点的边界
	int Left = NewWidth, Top = NewHeight;
	int Right = 0, Bottom = 0;
	for (int Y = 0; Y < NSRT.PointAmount; Y++)
	{
		if (Left > NSRT.PosX[Y])		Left = NSRT.PosX[Y];
		if (Top > NSRT.PosY[Y])			Top = NSRT.PosY[Y];
		if (Right < NSRT.PosX[Y])		Right = NSRT.PosX[Y];
		if (Bottom < NSRT.PosY[Y])		Bottom = NSRT.PosY[Y];
	}
	//	移位下
	for (int Y = 0; Y < NSRT.PointAmount; Y++)
	{
		NSRT.PosX[Y] -= Left;
		NSRT.PosY[Y] -= Top;
	}
	//	设置范围
	NSRT.Left = Left;
	NSRT.Top = Top;
	NSRT.Width = Right - Left + 1;		//	注意加1
	NSRT.Height = Bottom - Top + 1;
	//FreeMemory:
	if (Status != TM_STATUS_OK)
	{
		if (NSRT.PosX != NULL) { std::free(NSRT.PosX);					NSRT.PosX = NULL; }
		if (NSRT.PosY != NULL) { std::free(NSRT.PosY);					NSRT.PosY = NULL; }
		if (NSRT.GradientX != NULL) { std::free(NSRT.GradientX);			NSRT.GradientX = NULL; }
		if (NSRT.GradientY != NULL) { std::free(NSRT.GradientY);			NSRT.GradientY = NULL; }
		NSRT.Left = NSRT.Top = NSRT.Width = NSRT.Height = NSRT.PointAmount = 0;
	}
	if (Flag != NULL)	std::free(Flag);
	return Status;
}




//	获取多尺度算法时的自动缩放步长,使用了Halcon专利里的一篇文章
//	这个过程和TM_GetAutoContrast有很多是重叠的。
int PMAlignTool::TM_GetAutoScaleStep(HBitmap Template, HBitmap TemplateB, HBitmap Mask, float &ScaleRStep, float &ScaleCStep)
{
	int Status = TM_STATUS_OK;
	HBitmap Canny;
	float GravityX = 0, GravityY = 0;
	float MaxX = 0, MaxY = 0;
	int SumX = 0, SumY = 0, Amount = 0;
	ScaleRStep = 1.0f / Template.Width, ScaleCStep = 1.0f / Template.Height;

	bool HasMask = (Mask.Data != NULL);
	Canny.Width = TemplateB.Width, Canny.Height = TemplateB.Height, Canny.Stride = TemplateB.Stride;
	Canny.Data = (unsigned char *)malloc(Canny.Height * Canny.Stride * sizeof(unsigned char));
	if (Canny.Data == NULL)
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)		std::free(Canny.Data);
		return Status;
	}
	int Contrast = 0;
	Status = TM_GetAutoContrast(Template, Contrast);
	if (Status != TM_STATUS_OK)
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)		std::free(Canny.Data);
		return Status;
	}
	//	Canny计算用模糊后的图，这样特征点要少些，而且噪音的影响也小点了
	Status = TM_Canny(TemplateB.Data, Canny.Data, TemplateB.Width, TemplateB.Height, TemplateB.Stride, Contrast / 2, Contrast);
	if (Status != TM_STATUS_OK)
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (Canny.Data != NULL)			std::free(Canny.Data);
		return Status;
	}

	for (int Y = 0; Y < Canny.Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Canny.Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Mask.Stride;
		for (int X = 0; X < Canny.Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					SumX += X;
					SumY += Y;
					Amount++;
				}
			}
		}
	}
	GravityX = (float)SumX / Amount;
	GravityY = (float)SumY / Amount;

	for (int Y = 0; Y < Canny.Height; Y++)
	{
		unsigned char *LinePS = Canny.Data + Y * Canny.Stride;
		unsigned char *LinePM = HasMask == false ? NULL : Mask.Data + Y * Mask.Stride;
		for (int X = 0; X < Canny.Width; X++)
		{
			if (LinePS[X] == 255)		//	此处是否要考虑那些在图像边缘位置的特征点是否要计入在内？
			{
				//	如果没有蒙版或者蒙版值大于127
				if ((HasMask == false) || (LinePM[X] > 127))
				{
					MaxX = TM_Max(MaxX, TM_AbsF(X - GravityX));
					MaxY = TM_Max(MaxY, TM_AbsF(Y - GravityY));
				}
			}
		}
	}
	if (MaxX != 0)
	{
		ScaleCStep = 1.0f / MaxX;
	}
	if (MaxY != 0)
	{
		ScaleRStep = 1.0f / MaxY;
	}

	//FreeMemory:
	if (Canny.Data != NULL)			std::free(Canny.Data);
	return Status;
}





int PMAlignTool::TM_Canny(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold)
{
	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_NOTSUPPORTED;

	int Status = TM_STATUS_OK;
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned short));			//	后续Magnitude扩展需要，所以定义为unsigned short类型
	signed short *Dx = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	x方形的梯度，注意有负值
	signed short *Dy = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	y方向的梯度，注意有负值
	unsigned short *Magnitude = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));		//	幅值

	//	采用RowCopy这种凡方式再处理3*3或者5*5领域相关算法时，是我常用的一种优化技巧
	//	即不用分配很大的内存，又可以有效地处理边缘，而且还能使得算法支持In-Place操作
	if ((RowCopy == NULL) || (Dx == NULL) || (Dy == NULL) || (Magnitude == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (RowCopy != NULL)	std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);

		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	memcpy(Second, Src, 1);
	memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	memcpy(Second + Width + 1, Src + Width - 1, 1);

	memcpy(First, Second, Width + 2);												//	第一行和第二行一样

	memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src + Stride, Width);
	memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	//	计算X和Y方向的梯度和幅值
	for (int Y = 0; Y < Height; Y++)
	{
		signed short *LinePX = Dx + Y * Stride;
		signed short *LinePY = Dy + Y * Stride;
		unsigned short *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			//	交换一二三行的地址
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		//	最后一行数据了，这样第三行就只能直接从第二行拷贝过来
		if (Y == Height - 1)
		{
			memcpy(Third, Second, Width + 2);
		}
		else
		{
			//	左右各1个像素，加上中间的像素部分
			memcpy(Third, Src + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}

		for (int X = 0; X < Width; X++)
		{
			int Gx = First[X + 2] - First[X] + (Second[X + 2] - Second[X]) * 2 + Third[X + 2] - Third[X];
			int Gy = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePX[X] = Gx;
			LinePY[X] = Gy;
			LinePM[X] = TM_ClampI(Gx * Gx + Gy * Gy, 0, 65535);
		}
	}

	HighThreshold = HighThreshold * HighThreshold;		//	opencv的版本
	LowThreshold = LowThreshold * LowThreshold;

	//	用个括号可以解决变量相同引起的命名烦恼
	//	下面进行了非极大值抑制以及双阈值控制
	{
		const int CANNY_SHIFT = 15;
		const int TG22 = (int)(0.4142135623730950488016887242097 * (1 << CANNY_SHIFT) + 0.5);	//	tan(22.5)

		memset(Dest, 0, Height * Stride);								//	先把整体的标志设置为0
		unsigned short *First = (unsigned short *)RowCopy;
		unsigned short *Second = (unsigned short *)RowCopy + Width + 2;
		unsigned short *Third = (unsigned short *)RowCopy + (Width + 2) * 2;

		memcpy(Second, Magnitude, sizeof(unsigned short));
		memcpy(Second + 1, Magnitude, Width * sizeof(unsigned short));													//	拷贝数据到中间位置
		memcpy(Second + Width + 1, Magnitude + Width - 1, sizeof(unsigned short));

		memcpy(First, Second, (Width + 2) * sizeof(unsigned short));													//	第一行和第二行一样

		memcpy(Third, Magnitude + Stride, sizeof(unsigned short));														//	拷贝第二行数据
		memcpy(Third + 1, Magnitude + Stride, Width * sizeof(unsigned short));
		memcpy(Third + Width + 1, Magnitude + Stride + Width - 1, sizeof(unsigned short));

		for (int Y = 0; Y < Height; Y++)
		{
			signed short *LinePX = Dx + Y * Stride;
			signed short *LinePY = Dy + Y * Stride;
			unsigned char *LinePD = Dest + Y * Stride;
			if (Y != 0)
			{
				unsigned short *Temp = First; First = Second; Second = Third; Third = Temp;
			}
			if (Y == Height - 1)
			{
				memcpy(Third, Second, (Width + 2) * sizeof(unsigned short));
			}
			else
			{
				memcpy(Third, Magnitude + (Y + 1) * Stride, sizeof(unsigned short));
				memcpy(Third + 1, Magnitude + (Y + 1) * Stride, Width * sizeof(unsigned short));							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + Width + 1, Magnitude + (Y + 1) * Stride + Width - 1, sizeof(unsigned short));
			}
			//	非极值抑制可以和双阈值控制在同一个代码里处理
			for (int X = 0; X < Width; X++)				//	E:\Opencv 3.0\opencv\sources\modules\imgproc\src\canny.cpp
			{
				int Current = Second[X + 1];						// 当前象素的梯度幅度
				if (Current > LowThreshold)
				{
					int Gx = LinePX[X], Gy = LinePY[X];				// x，y方向导数
					int AbsGx = TM_Abs(Gx), AbsGy = TM_Abs(Gy) << CANNY_SHIFT;;

					int tg22x = AbsGx * TG22;
					if (AbsGy < tg22x)
					{
						if ((Current > Second[X]) && (Current >= Second[X + 2]))		//	注意这里只能有一个等于号，否则容易出现宽度为2的边缘
						{
							if (Current > HighThreshold)			//	绝对是边缘
								LinePD[X] = 255;
							else
								LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
						}
					}
					else
					{
						int tg67x = tg22x + (AbsGx << (CANNY_SHIFT + 1));
						if (AbsGy > tg67x)
						{
							if ((Current > First[X + 1]) && (Current >= Third[X + 1]))
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
							}
						}
						else
						{
							int Flag = (Gx ^ Gy) < 0 ? -1 : 1;
							if ((Current > First[X + 1 + Flag]) && (Current >= Third[X + 1 - Flag]))
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点，弱边缘点
							}
						}
					}
				}
			}
		}
	}
	//	两个阈值相等，从上面的代码可以看出，很明显就不存在强弱边缘的区分了
	if (LowThreshold == HighThreshold) {
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);
		return Status;
	}

	//	判定依据有多种。有的人是判定弱边缘点的8邻域中是否存在强边缘，如果有则将弱边缘设置成强的。没有就认为是假边缘。
	//	另一种方案是用搜索算法，通过强边缘点，搜索8领域是否存在弱边缘，如果有，以弱边缘点为中心继续搜索，直到搜索不到弱边缘截止.
	{
		unsigned short *GrowQueueX = (unsigned short *)Dx;		//	利用上面的重复内存
		unsigned short *GrowQueueY = (unsigned short *)Dy;
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePD = Dest + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				if (LinePD[X] == 255)							//	8领域的区域生长，当前点是个强边缘
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];    //	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int YY = CurrentY - 1;
						if (YY >= 0)							//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)			//	是个弱边缘点
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						{
							int StartScan = CurrentY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
						}

						YY = CurrentY + 1;
						if (YY < Height)		//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						StartPos++;
					}
				}
			}
		}
	}
	//FreeMemory:
	if (RowCopy != NULL)		std::free(RowCopy);
	if (Dx != NULL)				std::free(Dx);
	if (Dy != NULL)				std::free(Dy);
	if (Magnitude != NULL)		std::free(Magnitude);

	return Status;

}


int PMAlignTool::TM_Canny_zytest(unsigned char *Src, unsigned char *Dest, int Width, int Height, int Stride, int LowThreshold, int HighThreshold, int radius)
{


	int Channel = Stride / Width;
	if ((Src == NULL) || (Dest == NULL))						return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))							return TM_STATUS_INVALIDPARAMETER;
	if (Channel != 1) 											return TM_STATUS_NOTSUPPORTED;
	//
	int Status = TM_STATUS_OK;
	unsigned char *RowCopy = (unsigned char *)malloc((Width + 2) * 3 * sizeof(unsigned short));			//	后续Magnitude扩展需要，所以定义为unsigned short类型
	signed short *Dx = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	x方形的梯度，注意有负值
	signed short *Dy = (signed short *)malloc(Height * Stride * sizeof(signed short));					//	y方向的梯度，注意有负值
	unsigned short *Magnitude = (unsigned short *)malloc(Height * Stride * sizeof(unsigned short));		//	幅值
	//
	if ((RowCopy == NULL) || (Dx == NULL) || (Dy == NULL) || (Magnitude == NULL))
	{
		Status = TM_STATUS_OUTOFMEMORY;
		//
		if (RowCopy != NULL)	std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);

		return Status;
	}

	unsigned char *First = RowCopy;
	unsigned char *Second = RowCopy + Width + 2;
	unsigned char *Third = RowCopy + (Width + 2) * 2;

	memcpy(Second, Src, 1);
	memcpy(Second + 1, Src, Width);													//	拷贝数据到中间位置
	memcpy(Second + Width + 1, Src + Width - 1, 1);

	memcpy(First, Second, Width + 2);												//	第一行和第二行一样

	memcpy(Third, Src + Stride, 1);													//	拷贝第二行数据
	memcpy(Third + 1, Src + Stride, Width);
	memcpy(Third + Width + 1, Src + Stride + Width - 1, 1);

	//	计算X和Y方向的梯度和幅值
	for (int Y = 0; Y < Height; Y++)
	{
		signed short *LinePX = Dx + Y * Stride;
		signed short *LinePY = Dy + Y * Stride;
		unsigned short *LinePM = Magnitude + Y * Stride;
		if (Y != 0)
		{
			//	交换一二三行的地址
			unsigned char *Temp = First; First = Second; Second = Third; Third = Temp;
		}
		//	最后一行数据了，这样第三行就只能直接从第二行拷贝过来
		if (Y == Height - 1)
		{
			memcpy(Third, Second, Width + 2);
		}
		else
		{
			//	左右各1个像素，加上中间的像素部分
			memcpy(Third, Src + (Y + 1) * Stride, 1);
			memcpy(Third + 1, Src + (Y + 1) * Stride, Width);
			memcpy(Third + Width + 1, Src + (Y + 1) * Stride + Width - 1, 1);
		}

		for (int X = 0; X < Width; X++)
		{
			int Gx = First[X + 2] - First[X] + (Second[X + 2] - Second[X]) * 2 + Third[X + 2] - Third[X];
			int Gy = First[X] + First[X + 2] + (First[X + 1] - Third[X + 1]) * 2 - Third[X] - Third[X + 2];
			LinePX[X] = Gx;
			LinePY[X] = Gy;
			LinePM[X] = TM_ClampI(Gx * Gx + Gy * Gy, 0, 65535);
		}
	}

	HighThreshold = HighThreshold * HighThreshold;		//	opencv的版本
	LowThreshold = LowThreshold * LowThreshold;


	//	下面进行了非极大值抑制以及双阈值控制
	{
		const int CANNY_SHIFT = 15;
		const int TG22 = (int)(0.4142135623730950488016887242097 * (1 << CANNY_SHIFT) + 0.5);	//	tan(22.5)

		memset(Dest, 0, Height * Stride);								//	先把整体的标志设置为0
		unsigned short *First = (unsigned short *)RowCopy;
		unsigned short *Second = (unsigned short *)RowCopy + Width + 2;
		unsigned short *Third = (unsigned short *)RowCopy + (Width + 2) * 2;

		memcpy(Second, Magnitude, sizeof(unsigned short));
		memcpy(Second + 1, Magnitude, Width * sizeof(unsigned short));													//	拷贝数据到中间位置
		memcpy(Second + Width + 1, Magnitude + Width - 1, sizeof(unsigned short));

		memcpy(First, Second, (Width + 2) * sizeof(unsigned short));													//	第一行和第二行一样

		memcpy(Third, Magnitude + Stride, sizeof(unsigned short));														//	拷贝第二行数据
		memcpy(Third + 1, Magnitude + Stride, Width * sizeof(unsigned short));
		memcpy(Third + Width + 1, Magnitude + Stride + Width - 1, sizeof(unsigned short));

		for (int Y = 0; Y < Height; Y++)
		{
			signed short *LinePX = Dx + Y * Stride;
			signed short *LinePY = Dy + Y * Stride;
			unsigned char *LinePD = Dest + Y * Stride;
			if (Y != 0)
			{
				unsigned short *Temp = First; First = Second; Second = Third; Third = Temp;
			}
			if (Y == Height - 1)
			{
				memcpy(Third, Second, (Width + 2) * sizeof(unsigned short));
			}
			else
			{
				memcpy(Third, Magnitude + (Y + 1) * Stride, sizeof(unsigned short));
				memcpy(Third + 1, Magnitude + (Y + 1) * Stride, Width * sizeof(unsigned short));							//	由于备份了前面一行的数据，这里即使Src和Dest相同也是没有问题的
				memcpy(Third + Width + 1, Magnitude + (Y + 1) * Stride + Width - 1, sizeof(unsigned short));
			}
			////	非极值抑制可以和双阈值控制在同一个代码里处理
			for (int X = 0; X < Width; X++)				//	E:\Opencv 3.0\opencv\sources\modules\imgproc\src\canny.cpp
			{
				int Current = Second[X + 1];						// 当前象素的梯度幅度
				if (Current > LowThreshold)
				{
					int Gx = LinePX[X], Gy = LinePY[X];				// x，y方向导数
					int AbsGx = TM_Abs(Gx), AbsGy = TM_Abs(Gy) << CANNY_SHIFT;;

					int tg22x = AbsGx * TG22;
					if (AbsGy < tg22x)
					{
						if ((Current >= Second[X]) && (Current > Second[X + 2]))		//	注意这里只能有一个等于号，否则容易出现宽度为2的边缘
						{
							if (Current > HighThreshold)			//	绝对是边缘
								LinePD[X] = 255;
							else
								LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
						}
					}
					else
					{
						int tg67x = tg22x + (AbsGx << (CANNY_SHIFT + 1));
						if (AbsGy > tg67x)
						{
							if ((Current >= First[X + 1]) && (Current > Third[X + 1]))
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点
							}
						}
						else
						{
							int Flag = (Gx ^ Gy) < 0 ? -1 : 1;
							if (((Current >= First[X + 1 + Flag]) && (Current > Third[X + 1 - Flag]))
								//&& (((Current >= Second[X]) && (Current > Second[X + 2]))||
								//((Current >= First[X + 1]) && (Current >Third[X + 1])))
								)
							{
								if (Current > HighThreshold)			//	绝对是边缘
									LinePD[X] = 255;
								else
									LinePD[X] = 127;					//	介于LowThreshold和HighThreshold之间的点，弱边缘点
							}
						}
					}
				}
			}
		}
	}
	//	两个阈值相等，从上面的代码可以看出，很明显就不存在强弱边缘的区分了
	if (LowThreshold == HighThreshold) {
		//
		if (RowCopy != NULL)		std::free(RowCopy);
		if (Dx != NULL)			std::free(Dx);
		if (Dy != NULL)			std::free(Dy);
		if (Magnitude != NULL)	std::free(Magnitude);
		return Status;
	}




	cv::Mat imagecanny(Height, Width, CV_8UC1, Dest, Stride);
	cv::Mat imagesrc(Height, Width, CV_8UC1, Src, Stride);






	//	判定依据有多种。有的人是判定弱边缘点的8邻域中是否存在强边缘，如果有则将弱边缘设置成强的。没有就认为是假边缘。
	//	另一种方案是用搜索算法，通过强边缘点，搜索8领域是否存在弱边缘，如果有，以弱边缘点为中心继续搜索，直到搜索不到弱边缘截止.
	{
		unsigned short *GrowQueueX = (unsigned short *)Dx;		//	利用上面的重复内存
		unsigned short *GrowQueueY = (unsigned short *)Dy;
		for (int Y = 0; Y < Height; Y++)
		{
			unsigned char *LinePD = Dest + Y * Stride;
			for (int X = 0; X < Width; X++)
			{
				if (LinePD[X] == 255)							//	8领域的区域生长，当前点是个强边缘
				{
					int StartPos = 0, EndPos = 0;
					GrowQueueX[StartPos] = X;
					GrowQueueY[StartPos] = Y;
					while (StartPos <= EndPos)
					{
						int CurrentX = GrowQueueX[StartPos];    //	当前种子点的坐标
						int	CurrentY = GrowQueueY[StartPos];
						int YY = CurrentY - 1;
						if (YY >= 0)							//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)			//	是个弱边缘点
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						{
							int StartScan = CurrentY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = CurrentY;
								}
							}
						}

						YY = CurrentY + 1;
						if (YY < Height)		//	判断象素(xx，yy) 是否在图像内部
						{
							int StartScan = YY * Stride;
							int XX = CurrentX - 1;
							if (XX >= 0)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}

							int Index = StartScan + CurrentX;
							if (Dest[Index] == 127)
							{
								Dest[Index] = 255;
								EndPos++;
								GrowQueueX[EndPos] = CurrentX;
								GrowQueueY[EndPos] = YY;
							}
							XX = CurrentX + 1;
							if (XX < Width)
							{
								int Index = StartScan + XX;
								if (Dest[Index] == 127)
								{
									Dest[Index] = 255;
									EndPos++;
									GrowQueueX[EndPos] = XX;
									GrowQueueY[EndPos] = YY;
								}
							}
						}
						StartPos++;
					}
				}
			}
		}
	}
	//FreeMemory:
	if (RowCopy != NULL)		std::free(RowCopy);
	if (Dx != NULL)				std::free(Dx);
	if (Dy != NULL)				std::free(Dy);
	if (Magnitude != NULL)		std::free(Magnitude);

	return Status;

}


//	按照Halcon的规则校正最顶层的缩放参数
void PMAlignTool::TM_CorrectScale(float &ScaleMin, float &ScaleMax, float &ScaleStep)
{
	float OldScaleMin = ScaleMin, OldScaleMax = ScaleMax;

	//	If the range of scales is not an integer multiple of ScaleStep, ScaleStep is modified accordingly.
	int N = (int)roundf((ScaleMax - ScaleMin) / ScaleStep);		//	四舍五入
	if (TM_AbsF(ScaleMax - ScaleMin - ScaleStep * N) > TM_EPS)	//	不能被整除，注意要取绝对值	
	{
		ScaleStep = (ScaleMax - ScaleMin) / N;					//	重新计算
	}

	//	To ensure a sampling of the range of possible scales that is independent of the given ScaleMin, the range of possible scales is modified as follows :
	//	If there is no positive integer value n such that ScaleMin plus n times ScaleStep is exactly 0.0, ScaleMin is decreased by up to ScaleStep and ScaleMax 
	//	is increased such that the range of possible scales is increased by ScaleStep.

	int T = (int)(-ScaleMin / ScaleStep);
	if (TM_AbsF(ScaleMin + ScaleStep * T) > TM_EPS)		//	如果找不到一个整数（不一定是正整数）是的AngleStart加上整数*AngleStep达到0，则适当修正AngleStep和AngleExtent
	{
		ScaleMin = -ScaleStep * T;
		ScaleMax += ScaleStep;							//	同时为了保证搜索范围，这个AngleExtent必须同步增加一个步长
	}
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








//////////////////////////////////////////////////////////////////////////////////////run相关的私有函数



bool are_m128i_equal(__m128i a, __m128i b) {
	__m128i result = _mm_cmpeq_epi8(a, b);
	int mask = _mm_movemask_epi8(result);
	return mask == 0xFFFF;
}

bool  PMAlignTool::is_first_8bytes_all_ones(__m128i value) {
	return are_m128i_equal(value, tocompare);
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
	if (RowCopyMask == NULL)	return TM_STATUS_OUTOFMEMORY;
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
	return TM_STATUS_OK;
}







/// 【用在最顶层金字塔匹配】带贪心度的全图归一化梯度匹配
int PMAlignTool::TM_Shape_MatchTemplate_Greed(HBitmap Src, Shape_RotatedTemplate NSRT, float *GradX_S, float *GradY_S, int Metric, float MinScore, float Greediness, float *Score)
{
	int Status = TM_STATUS_OK;
	int SrcW = Src.Width, SrcH = Src.Height;
	int TemplateW = NSRT.Width, TemplateH = NSRT.Height;
	int ValidW = SrcW - TemplateW + 1, ValidH = SrcH - TemplateH + 1;		//	Score坐标中实际有效的数据量
	if (NSRT.PointAmount == 0)											//	如果模板是一个纯色的图像，那还匹配个屁啊
	{
		memset(Score, 0, ValidW * ValidH * sizeof(float));
	}
	else
	{

		int PointAmount = NSRT.PointAmount;
		float InvSampleAmount = 1.0f / PointAmount;
		unsigned short *PosX = NSRT.PosX, *PosY = NSRT.PosY;
		float *GradientX_T = NSRT.GradientX, *GradientY_T = NSRT.GradientY;		//	这样引用少了结构体偏移量的计算，能一定程度提高计算速度
		int *Offset = (int *)malloc(PointAmount * sizeof(int));					//	模板中的边缘点在原图中的偏移量	
		float *Threshold = (float *)malloc((PointAmount / 4) * sizeof(float));	//	只在SSE代码里添加这个判断，如果要改成C的代码，注意修改
		if ((Offset == NULL) || (Threshold == NULL))
		{
			Status = TM_STATUS_NULLREFRENCE;
			//
			if (Offset != NULL)			std::free(Offset);
			if (Threshold != NULL)		std::free(Threshold);
		}
		TM_GetGreedinessThreshold(Greediness, MinScore, NSRT.PointAmount, Threshold);
		for (int Z = 0; Z < NSRT.PointAmount; Z++)
		{
			Offset[Z] = PosY[Z] * SrcW + PosX[Z];
		}
		int StartIndex = 0;
		for (int Z = 0; Z < PointAmount / 4; Z++)		//	数据大于0，才需要做判断的
		{
			if (Threshold[Z] >= 0)
			{
				StartIndex = Z;
				break;
			}
		}
		int BlockSizeX = 4, BlockX = ValidW / BlockSizeX;
		int BlockSizeZ = 4, BlockZ = PointAmount / BlockSizeZ;

		for (int Y = 0; Y < ValidH; Y++)
		{
			float *LinePN = Score + Y * ValidW;
			for (int X = 0; X < BlockX * BlockSizeX; X += BlockSizeX)
			{
				int SrcPos = Y * SrcW + X;
				float Score0 = 0, Score1 = 0, Score2 = 0, Score3 = 0;
				float Sum0 = 0, Sum1 = 0, Sum2 = 0, Sum3 = 0;
				bool Flag = false;
				__m128 Sum128 = _mm_setzero_ps();
				for (int Z = 0, CurrentIndex = 0; Z < BlockZ * BlockSizeZ; Z += BlockSizeZ, CurrentIndex++)
				{
					//	从模板的特征点中加载连续的4个梯度向量，这四个
					//	TX0	TX1	TX2	TX3
					__m128 GradX_T_128 = _mm_loadu_ps(GradientX_T + Z);
					//	TY0	TY1	TY2	TY3
					__m128 GradY_T_128 = _mm_loadu_ps(GradientY_T + Z);

					//	SX0_0	SX0_1	SX0_2	SX0_3
					__m128 GradX_S0_128 = _mm_loadu_ps(GradX_S + Offset[Z + 0] + SrcPos);
					//	SY0_0	SY0_1	SY0_2	SY0_3
					__m128 GradY_S0_128 = _mm_loadu_ps(GradY_S + Offset[Z + 0] + SrcPos);
					//	SX1_0	SX1_1	SX1_2	SX1_3
					__m128 GradX_S1_128 = _mm_loadu_ps(GradX_S + Offset[Z + 1] + SrcPos);
					//	SY1_0	SY1_1	SY1_2	SY1_3
					__m128 GradY_S1_128 = _mm_loadu_ps(GradY_S + Offset[Z + 1] + SrcPos);
					//	SX2_0	SX2_1	SX2_2	SX2_3
					__m128 GradX_S2_128 = _mm_loadu_ps(GradX_S + Offset[Z + 2] + SrcPos);
					//	SY2_0	SY2_1	SY2_2	SY2_3
					__m128 GradY_S2_128 = _mm_loadu_ps(GradY_S + Offset[Z + 2] + SrcPos);
					//	SX3_0	SX3_1	SX3_2	SX3_3
					__m128 GradX_S3_128 = _mm_loadu_ps(GradX_S + Offset[Z + 3] + SrcPos);
					//	SY3_0	SY3_1	SY3_2	SY3_3
					__m128 GradY_S3_128 = _mm_loadu_ps(GradY_S + Offset[Z + 3] + SrcPos);

					//	TX0 * SX0_0 + TY0 * SY0_0	TX0 * SX0_1 + TY0 * SY0_1		TX0 * SX0_2 + TY0 * SY0_2		TX0 * SX0_3 + TY0 * SY0_3
					__m128 Dot0 = _mm_add_ps(_mm_mul_ps(GradX_S0_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(0, 0, 0, 0))), _mm_mul_ps(GradY_S0_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(0, 0, 0, 0))));
					//	TX1 * SX1_0 + TY1 * SY1_0	TX1 * SX1_1 + TY1 * SY1_1		TX1 * SX1_2 + TY1 * SY1_2		TX1 * SX1_3 + TY1 * SY1_3
					__m128 Dot1 = _mm_add_ps(_mm_mul_ps(GradX_S1_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(1, 1, 1, 1))), _mm_mul_ps(GradY_S1_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(1, 1, 1, 1))));
					//	TX2 * SX2_0 + TY2 * SY2_0	TX2 * SX2_1 + TY2 * SY2_1		TX2 * SX2_2 + TY2 * SY2_2		TX2 * SX2_3 + TY2 * SY2_3
					__m128 Dot2 = _mm_add_ps(_mm_mul_ps(GradX_S2_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(2, 2, 2, 2))), _mm_mul_ps(GradY_S2_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(2, 2, 2, 2))));
					//	TX3 * SX3_0 + TY3 * SY3_0	TX3 * SX3_1 + TY3 * SY3_1		TX3 * SX3_2 + TY3 * SY3_2		TX3 * SX3_3 + TY3 * SY3_3
					__m128 Dot3 = _mm_add_ps(_mm_mul_ps(GradX_S3_128, _mm_shuffle_ps(GradX_T_128, GradX_T_128, _MM_SHUFFLE(3, 3, 3, 3))), _mm_mul_ps(GradY_S3_128, _mm_shuffle_ps(GradY_T_128, GradY_T_128, _MM_SHUFFLE(3, 3, 3, 3))));
					//是否忽略局部的极性
					if (Metric == TM_Metric_Ignore_Local_Polarity) {
						Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(_mm_abs_ps(Dot0), _mm_abs_ps(Dot1)), _mm_add_ps(_mm_abs_ps(Dot2), _mm_abs_ps(Dot3))));
					}
					else {
						Sum128 = _mm_add_ps(Sum128, _mm_add_ps(_mm_add_ps(Dot0, Dot1), _mm_add_ps(Dot2, Dot3)));
					}
					//
					if (CurrentIndex >= StartIndex) {
						if (Metric == TM_Metric_Ignore_Global_Polarity) {
							//	四个点全部都不可能答案都达到预定的值了，则这四个点停止计算
							//	这里其实和真正的算法有所却别，如果是C写的话，只要有一个点达不到预定值，则停止，但是SSE里不能这样
							//	但是相邻的几个点因为信息比较相似，因此，基本差不多在相似的位置达到停止值
							if (_mm_movemask_ps(_mm_cmplt_ps(_mm_abs_ps(Sum128), _mm_set1_ps(Threshold[CurrentIndex]))) == 15) {
								Flag = true;		//	说明他们不可能达到完美指定的得分值了
								break;
							}
						}
						else
						{
							if (_mm_movemask_ps(_mm_cmplt_ps(Sum128, _mm_set1_ps(Threshold[CurrentIndex]))) == 15) {
								Flag = true;		//	说明他们不可能达到完美指定的得分值了
								break;
							}
						}
					}
				}
				if (Flag == false)
				{
					//	剩下的也没必要用贪心了
					for (int Z = BlockZ * BlockSizeZ; Z < PointAmount; Z++)
					{
						float GradX_T0 = GradientX_T[Z], GradY_T0 = GradientY_T[Z];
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
						Score0 = TM_AbsF(Sum0) * InvSampleAmount;
						Score1 = TM_AbsF(Sum1) * InvSampleAmount;
						Score2 = TM_AbsF(Sum2) * InvSampleAmount;
						Score3 = TM_AbsF(Sum3) * InvSampleAmount;
					}
					else
					{
						Score0 = Sum0 * InvSampleAmount;
						Score1 = Sum1 * InvSampleAmount;
						Score2 = Sum2 * InvSampleAmount;
						Score3 = Sum3 * InvSampleAmount;
					}
				}
				else
				{
					if (Metric == TM_Metric_Use_Polarity)
						Score0 = Score1 = Score2 = Score3 = -1;
					else
						Score0 = Score1 = Score2 = Score3 = 0;
				}
				LinePN[X + 0] = Score0;
				LinePN[X + 1] = Score1;
				LinePN[X + 2] = Score2;
				LinePN[X + 3] = Score3;
			}

			//	后面的几个元素如果带贪婪度不好用SIMD优化的，直接调用了原始的
			for (int X = BlockX * BlockSizeX; X < ValidW; X++)
			{
				int SrcPos = Y * SrcW + X;
				float Sum = 0;
				for (int Z = 0; Z < PointAmount; Z++)
				{
					float GradX_T = GradientX_T[Z], GradY_T = GradientY_T[Z];
					int IndexS = (Offset[Z] + SrcPos);
					float GradX_SS = GradX_S[IndexS], GradY_SS = GradY_S[IndexS];
					float Dot = GradX_T * GradX_SS + GradY_T * GradY_SS;
					if (Metric == TM_Metric_Ignore_Local_Polarity)
						Sum += TM_AbsF(Dot);
					else
						Sum += Dot;
				}
				if (Metric == TM_Metric_Ignore_Global_Polarity)
					LinePN[X] = TM_AbsF(Sum) * InvSampleAmount;
				else
					LinePN[X] = Sum * InvSampleAmount;
				if ((LinePN[X] > 1) || (LinePN[X] < -1))	LinePN[X] = 0;
			}
		}
		//FreeMemory:
		if (Offset != NULL)		std::free(Offset);
		if (Threshold != NULL)		std::free(Threshold);
	}
	return Status;
}






//	计算每一层的最小的分数，越往高层，对应的得分也需要相应的降低
float PMAlignTool::TM_GetMinScore(float MinScore, int NumLevel, int MaxLevel, float Cof)   // = 0.98
{
	if (NumLevel >= MaxLevel)	return -1;
	float Score = MinScore;
	for (int Y = 0; Y < NumLevel; Y++)
	{
		Score = Score * Cof;			//	似乎加了亚像素后，这里可以取的比较大了，有利于速度的提高
	}
	return Score;
}


////zhangyuantest
//float PMAlignTool::TM_GetMinScore(float MinScore, int NumLevel, int MaxLevel, float Cof) // e.g., Cof = 0.9
//{
//	if (NumLevel >= MaxLevel) return -1;
//	float decayFactor = pow(Cof, NumLevel); // Cof^NumLevel
//	float Score = MinScore * decayFactor;
//	return Score;
//}





int PMAlignTool::TM_MaxFilter5X5_F(float *Src, float *Dest, int Width, int Height)
{
	if ((Src == NULL) || (Dest == NULL))					return TM_STATUS_NULLREFRENCE;
	if ((Width <= 0) || (Height <= 0))						return TM_STATUS_INVALIDPARAMETER;

	float *RowCopy = (float *)malloc((Width + 4) * 5 * sizeof(float));
	if (RowCopy == NULL)	return TM_STATUS_OUTOFMEMORY;

	float *First = RowCopy;
	float *Second = RowCopy + (Width + 4);
	float *Third = RowCopy + (Width + 4) * 2;
	float *Four = RowCopy + (Width + 4) * 3;
	float *Five = RowCopy + (Width + 4) * 4;

	memcpy(Third, Src, sizeof(float));
	memcpy(Third + 1, Src, sizeof(float));
	memcpy(Third + 2, Src, Width * sizeof(float));												//	拷贝数据到中间位置
	memcpy(Third + (Width + 2), Src + (Width - 1), sizeof(float));
	memcpy(Third + (Width + 3), Src + (Width - 1), sizeof(float));

	memcpy(First, Third, (Width + 4) * sizeof(float));													//	第一行和第三行一样
	memcpy(Second, Third, (Width + 4) * sizeof(float));													//	第二行和第三行一样

	memcpy(Four, Src + Width, sizeof(float));
	memcpy(Four + 1, Src + Width, sizeof(float));
	memcpy(Four + 2, Src + Width, Width * sizeof(float));
	memcpy(Four + (Width + 2), Src + Width + (Width - 1), sizeof(float));
	memcpy(Four + (Width + 3), Src + Width + (Width - 1), sizeof(float));

	memcpy(Five, Src + Width * 2, sizeof(float));
	memcpy(Five + 1, Src + Width * 2, sizeof(float));
	memcpy(Five + 2, Src + Width * 2, Width * sizeof(float));
	memcpy(Five + (Width + 2), Src + Width * 2 + (Width - 1), sizeof(float));
	memcpy(Five + (Width + 3), Src + Width * 2 + (Width - 1), sizeof(float));

	int BlockSize = 4, Block = Width / BlockSize;

	for (int Y = 0; Y < Height; Y++)
	{
		float *LinePS = Src + Y * Width;
		float *LinePD = Dest + Y * Width;
		if (Y != 0)
		{
			float *Temp = First; First = Second; Second = Third; Third = Four; Four = Five; Five = Temp;
		}
		if (Y == Height - 2)
		{
			memcpy(Five, Four, (Width + 4) * sizeof(float));
		}
		else if (Y == Height - 1)
		{
			memcpy(Five, Third, (Width + 4) * sizeof(float));
			memcpy(Four, Third, (Width + 4) * sizeof(float));
		}
		else
		{
			memcpy(Five, Src + Width * (Y + 2), sizeof(float));
			memcpy(Five + 1, Src + Width * (Y + 2), sizeof(float));
			memcpy(Five + 2, Src + Width * (Y + 2), Width * sizeof(float));
			memcpy(Five + (Width + 2), Src + Width * (Y + 2) + (Width - 1), sizeof(float));
			memcpy(Five + (Width + 3), Src + Width * (Y + 2) + (Width - 1), sizeof(float));
		}
		for (int X = 0; X < Block * BlockSize; X += BlockSize)
		{
			__m128 P0 = _mm_loadu_ps(First + X + 0);
			__m128 P1 = _mm_loadu_ps(First + X + 1);
			__m128 P2 = _mm_loadu_ps(First + X + 2);
			__m128 P3 = _mm_loadu_ps(First + X + 3);
			__m128 P4 = _mm_loadu_ps(First + X + 4);

			__m128 P5 = _mm_loadu_ps(Second + X + 0);
			__m128 P6 = _mm_loadu_ps(Second + X + 1);
			__m128 P7 = _mm_loadu_ps(Second + X + 2);
			__m128 P8 = _mm_loadu_ps(Second + X + 3);
			__m128 P9 = _mm_loadu_ps(Second + X + 4);

			__m128 P10 = _mm_loadu_ps(Third + X + 0);
			__m128 P11 = _mm_loadu_ps(Third + X + 1);
			__m128 P12 = _mm_loadu_ps(Third + X + 2);
			__m128 P13 = _mm_loadu_ps(Third + X + 3);
			__m128 P14 = _mm_loadu_ps(Third + X + 4);

			__m128 P15 = _mm_loadu_ps(Four + X + 0);
			__m128 P16 = _mm_loadu_ps(Four + X + 1);
			__m128 P17 = _mm_loadu_ps(Four + X + 2);
			__m128 P18 = _mm_loadu_ps(Four + X + 3);
			__m128 P19 = _mm_loadu_ps(Four + X + 4);

			__m128 P20 = _mm_loadu_ps(Five + X + 0);
			__m128 P21 = _mm_loadu_ps(Five + X + 1);
			__m128 P22 = _mm_loadu_ps(Five + X + 2);
			__m128 P23 = _mm_loadu_ps(Five + X + 3);
			__m128 P24 = _mm_loadu_ps(Five + X + 4);

			__m128 Min0 = _mm_max_ps(_mm_max_ps(P0, P1), _mm_max_ps(P2, P3));
			__m128 Min1 = _mm_max_ps(_mm_max_ps(P4, P5), _mm_max_ps(P6, P7));
			__m128 Min2 = _mm_max_ps(_mm_max_ps(P8, P9), _mm_max_ps(P10, P11));
			__m128 Min3 = _mm_max_ps(_mm_max_ps(P13, P14), _mm_max_ps(P15, P16));
			__m128 Min4 = _mm_max_ps(_mm_max_ps(P17, P18), _mm_max_ps(P19, P20));
			__m128 Min5 = _mm_max_ps(_mm_max_ps(P21, P22), _mm_max_ps(P23, P24));

			__m128 Min012 = _mm_max_ps(_mm_max_ps(Min0, Min1), Min2);
			__m128 Min345 = _mm_max_ps(_mm_max_ps(Min3, Min4), Min5);

			_mm_storeu_ps(LinePD + X, _mm_max_ps(_mm_max_ps(Min012, Min345), P12));

		}
		for (int X = Block * BlockSize; X < Width; X++)
		{
			float P0 = First[X + 0];
			float P1 = First[X + 1];
			float P2 = First[X + 2];
			float P3 = First[X + 3];
			float P4 = First[X + 4];

			float P5 = Second[X + 0];
			float P6 = Second[X + 1];
			float P7 = Second[X + 2];
			float P8 = Second[X + 3];
			float P9 = Second[X + 4];

			float P10 = Third[X + 0];
			float P11 = Third[X + 1];
			float P12 = Third[X + 2];
			float P13 = Third[X + 3];
			float P14 = Third[X + 4];

			float P15 = Four[X + 0];
			float P16 = Four[X + 1];
			float P17 = Four[X + 2];
			float P18 = Four[X + 3];
			float P19 = Four[X + 4];

			float P20 = Five[X + 0];
			float P21 = Five[X + 1];
			float P22 = Five[X + 2];
			float P23 = Five[X + 3];
			float P24 = Five[X + 4];

			float Min0 = TM_Max(TM_Max(P0, P1), TM_Max(P2, P3));
			float Min1 = TM_Max(TM_Max(P4, P5), TM_Max(P6, P7));
			float Min2 = TM_Max(TM_Max(P8, P9), TM_Max(P10, P11));
			float Min3 = TM_Max(TM_Max(P13, P14), TM_Max(P15, P16));
			float Min4 = TM_Max(TM_Max(P17, P18), TM_Max(P19, P20));
			float Min5 = TM_Max(TM_Max(P21, P22), TM_Max(P23, P24));
			float Min012 = TM_Max(TM_Max(Min0, Min1), Min2);
			float Min345 = TM_Max(TM_Max(Min3, Min4), Min5);

			LinePD[X] = TM_Max(TM_Max(Min012, Min345), P12);
		}
	}
	std::free(RowCopy);
	return TM_STATUS_OK;

}







/// 计算贪心数据的一些阈值，注意这个函数只是为了SSE相关代码服务的
void PMAlignTool::TM_GetGreedinessThreshold(float Greediness, float MinScore, int PointAmount, float *Threshold)
{
	float NormMinScore = MinScore / PointAmount;
	float NormGreediness = ((1 - Greediness * MinScore) / (1 - Greediness)) / PointAmount;
	for (int Z = 0; Z < PointAmount / 4; Z++)		//	我只在SSE的代码里增加这个判断
	{
		//	后面的乘以((Z + 1) * 4)为考虑的局部得分的放大系数
		Threshold[Z] = TM_Min((MinScore - 1) + NormGreediness * ((Z + 1) * 4), NormMinScore * ((Z + 1) * 4)) * ((Z + 1) * 4);
	}
}











//	以Center点为中心坐标，顺时针旋转矩形
void PMAlignTool::TM_GetRotateRectanglePoint(PointF Center, PointF *Corner, int Width, int Height, float Angle)
{
	PointF P;
	float HalfW = Width * 0.5f, HalfH = Height * 0.5f;
	P.X = Center.X - HalfW, P.Y = Center.Y - HalfH;
	Corner[0] = TM_GetRotatePoint(Center, P, Angle);		//	左上角
	P.X = Center.X + HalfW, P.Y = Center.Y - HalfH;
	Corner[1] = TM_GetRotatePoint(Center, P, Angle);		//	右上角	
	P.X = Center.X + HalfW, P.Y = Center.Y + HalfH;
	Corner[2] = TM_GetRotatePoint(Center, P, Angle);		//	右下角
	P.X = Center.X - HalfW, P.Y = Center.Y + HalfH;
	Corner[3] = TM_GetRotatePoint(Center, P, Angle);		//	左下角
}



PointF  PMAlignTool::TM_GetRotatePoint(PointF Center, PointF P, float Angle)
{
	PointF Out;
	float SinValue = sinf(Angle);
	float CosValue = cosf(Angle);
	float OffsetX = P.X - Center.X;
	float OffsetY = P.Y - Center.Y;
	Out.X = CosValue * OffsetX - SinValue * OffsetY + Center.X;
	Out.Y = SinValue * OffsetX + CosValue * OffsetY + Center.Y;;
	return Out;
}




//	判断两个凸多边形是否相交，如果相交，返回重叠区域的顶点的坐标以及数量
//	P1， P2里的坐标点也要求按照顺时针排序的
void  PMAlignTool::TM_IntersectionPolygon(PointF *P1, PointF *P2, PointF *P, int Amount1, int Amount2, int &Amount)
{
	Amount = 0;
	//	1、通过枚举box1和box2的各条边界，求box1和box2的交点
	for (int Y = 0; Y < Amount1; Y++)
	{
		LineF C1;
		C1.Start.X = P1[Y].X;
		C1.Start.Y = P1[Y].Y;
		if (Y != Amount1 - 1)
		{
			C1.End.X = P1[Y + 1].X;
			C1.End.Y = P1[Y + 1].Y;
		}
		else
		{
			C1.End.X = P1[0].X;
			C1.End.Y = P1[0].Y;
		}
		for (int X = 0; X < Amount2; X++)
		{
			LineF C2;
			C2.Start.X = P2[X].X;
			C2.Start.Y = P2[X].Y;
			if (X != Amount2 - 1)
			{
				C2.End.X = P2[X + 1].X;
				C2.End.Y = P2[X + 1].Y;
			}
			else
			{
				C2.End.X = P2[0].X;
				C2.End.Y = P2[0].Y;
			}
			PointF Cross;
			bool Flag = TM_LineCross(C1, C2, Cross);
			if (Flag == true)
			{
				P[Amount].X = Cross.X;
				P[Amount].Y = Cross.Y;
				Amount++;
			}
		}
	}
	//	2、求box1在box2内部的点
	for (int Y = 0; Y < Amount1; Y++)
	{
		if (TM_IsPointInsidePolygon(P1[Y], P2, Amount2) == true)
		{
			P[Amount].X = P1[Y].X;
			P[Amount].Y = P1[Y].Y;
			Amount++;
		}
	}
	//	3、求box2在box1内部的点
	for (int Y = 0; Y < Amount2; Y++)
	{
		if (TM_IsPointInsidePolygon(P2[Y], P1, Amount1) == true)
		{
			P[Amount].X = P2[Y].X;
			P[Amount].Y = P2[Y].Y;
			Amount++;
		}
	}
}




//  判断两条线段是否相交,如果相交，则CrossPoint中保存了相交
//	的交点坐标，并返回true,否则返回false
bool  PMAlignTool::TM_LineCross(LineF Line1, LineF Line2, PointF &CrossPoint)
{
	PointF CA, BA, DA, BC, DC, AC;

	PointF A = Line1.Start, B = Line1.End;
	PointF C = Line2.Start, D = Line2.End;

	BA.X = B.X - A.X, BA.Y = B.Y - A.Y;
	CA.X = C.X - A.X, CA.Y = C.Y - A.Y;
	DA.X = D.X - A.X, DA.Y = D.Y - A.Y;

	//  两个三角形的面积同号则不相交，如果加上等号，即>=0，则表示其中一个为0
	//	此时其中一条线段端点落在另一条线段上，这个看情况决定是否要加上
	if (TM_VectorCross2d(CA, BA) * TM_VectorCross2d(DA, BA) > 0)
	{
		return false;
	}

	//	分开写，减少一些判断
	BC.X = B.X - C.X, BC.Y = B.Y - C.Y;
	DC.X = D.X - C.X, DC.Y = D.Y - C.Y;
	AC.X = A.X - C.X, AC.Y = A.Y - C.Y;

	if (TM_VectorCross2d(BC, DC) * TM_VectorCross2d(AC, DC) > 0)
	{
		return false;
	}

	float X1 = A.X, Y1 = A.Y;
	float X2 = B.X, Y2 = B.Y;
	float X3 = C.X, Y3 = C.Y;
	float X4 = D.X, Y4 = D.Y;
	float K = (X1 - X2) * (Y3 - Y4) - (Y1 - Y2) * (X3 - X4);

	if (K != 0)			//  不共线
	{
		float InvK = 1.0f / K;
		CrossPoint.X = ((X1 * Y2 - Y1 * X2) * (X3 - X4) - (X1 - X2) * (X3 * Y4 - Y3 * X4)) * InvK;
		CrossPoint.Y = ((X1 * Y2 - Y1 * X2) * (Y3 - Y4) - (Y1 - Y2) * (X3 * Y4 - Y3 * X4)) * InvK;
		return true;
	}
	return false;
}


//  二维平面向量的叉乘
float PMAlignTool::TM_VectorCross2d(PointF A, PointF B)
{
	return A.X * B.Y - A.Y * B.X;
}





//	使用向量叉乘计算多边形面积，前提是多边形所有点按顺时针顺序排列
float PMAlignTool::TM_GetPolygonArea(PointF *Polygon, int Amount)
{
	float Area = 0;
	for (int Y = 0; Y < Amount; Y++)
	{
		PointF Start, End;
		Start.X = Polygon[Y].X;
		Start.Y = Polygon[Y].Y;
		if (Y != Amount - 1)
		{
			End.X = Polygon[Y + 1].X;
			End.Y = Polygon[Y + 1].Y;
		}
		else
		{
			End.X = Polygon[0].X;
			End.Y = Polygon[0].Y;
		}

		Area += TM_VectorCross2d(Start, End);
	}
	return TM_AbsF(Area * 0.5f);
}





//  判断点是否在多边形内部,其原理为射线法，即从Point作一条水平线，
//  如果与Polygon的焦点数量为奇数，则在Polygon内，否则在Polygon外
//	注意这里的Polygon里的点必须都是经过了顺时针排序的（因为现在向左侧构造射线）。
bool PMAlignTool::TM_IsPointInsidePolygon(PointF P, PointF *Polygon, int Amount)
{
	bool InSide = false;
	float MinX = 100000000000.0f;
	//	求得当前多边形的最小X坐标
	for (int Y = 0; Y < Amount; Y++)
	{
		if (MinX > Polygon[Y].X) MinX = Polygon[Y].X;
	}
	// 做一条从Point到多边形最左端位置的水平(y保持不变)射线,注意终点的X坐标要在MinX的基础上减1
	LineF AssistL;
	AssistL.Start.X = P.X, AssistL.Start.Y = P.Y;
	AssistL.End.X = MinX - 1, AssistL.End.Y = P.Y;

	for (int Y = 0; Y < Amount; Y++)
	{
		LineF CurrentL;
		//	构建当前的线条数据
		CurrentL.Start.X = Polygon[Y].X;
		CurrentL.Start.Y = Polygon[Y].Y;
		if (Y != Amount - 1)
		{
			CurrentL.End.X = Polygon[Y + 1].X;
			CurrentL.End.Y = Polygon[Y + 1].Y;
		}
		else   //	构成一个闭环
		{
			CurrentL.End.X = Polygon[0].X;
			CurrentL.End.Y = Polygon[0].Y;
		}
		//  为了排除特殊情况,只有在线段的一个端点在射线下方，另一个端点在射线上方或者射线上的时候，才认为线段与射线相交
		if ((TM_Min(CurrentL.Start.Y, CurrentL.End.Y) < P.Y) && (TM_Max(CurrentL.Start.Y, CurrentL.End.Y) >= P.Y))
		{
			PointF Cross;
			bool Flag = TM_LineCross(AssistL, CurrentL, Cross);
			//	相交且交点坐标在起点的左边
			if ((Flag == true) && (Cross.X <= P.X))
			{
				InSide = !InSide;		//	奇	偶  奇	偶
			}
		}
	}
	return InSide;
}





//zhangyuantest：这个函数添加了极值点的左右截断
int PMAlignTool::TM_SubPixel1D(float Pos0, float Pos1, float Pos2, float Value0, float Value1, float Value2, float &Pos)
{
	double M[3 * 3], N[3 * 3], MN[3 * 3], InvMN[3 * 3], T[3 * 3], ZZ[3], Beta[3];

	M[0] = Pos0 * Pos0, M[1] = Pos0; M[2] = 1;
	M[3] = Pos1 * Pos1, M[4] = Pos1; M[5] = 1;
	M[6] = Pos2 * Pos2, M[7] = Pos2; M[8] = 1;
	ZZ[0] = Value0, ZZ[1] = Value1, ZZ[2] = Value2;

	TM_Transpose_Matrix3X3(M, N);
	TM_Mul_Matrix3X3(N, M, MN);
	if (TM_InvMatrix(MN, InvMN, 3) != TM_STATUS_OK) return TM_STATUS_OUTOFMEMORY;
	TM_Mul_Matrix3X3(InvMN, N, T);
	TM_Mul_Matrix3X1(T, ZZ, Beta);

	if (Beta[0] < 0)
	{
		Pos = (float)(-Beta[1] / (2 * Beta[0]));
		//
		if (Pos < Pos0) {
			Pos = Pos0;
		}
		else if (Pos > Pos2) {
			Pos = Pos2;
		}
	}
	else
	{
		Pos = Pos1;								//	否则在这个区间没有最大值，返回中间那个值
	}
	return TM_STATUS_OK;
}







inline void PMAlignTool::TM_Transpose_Matrix3X3(double *A, double *B)
{
	B[0] = A[0]; B[1] = A[3]; B[2] = A[6];
	B[3] = A[1]; B[4] = A[4]; B[5] = A[7];
	B[6] = A[2]; B[7] = A[5]; B[8] = A[8];
}




inline void PMAlignTool::TM_Mul_Matrix3X3(double *A, double *B, double *C)
{
	C[0] = A[0] * B[0] + A[1] * B[3] + A[2] * B[6];
	C[1] = A[0] * B[1] + A[1] * B[4] + A[2] * B[7];
	C[2] = A[0] * B[2] + A[1] * B[5] + A[2] * B[8];
	C[3] = A[3] * B[0] + A[4] * B[3] + A[5] * B[6];
	C[4] = A[3] * B[1] + A[4] * B[4] + A[5] * B[7];
	C[5] = A[3] * B[2] + A[4] * B[5] + A[5] * B[8];
	C[6] = A[6] * B[0] + A[7] * B[3] + A[8] * B[6];
	C[7] = A[6] * B[1] + A[7] * B[4] + A[8] * B[7];
	C[8] = A[6] * B[2] + A[7] * B[5] + A[8] * B[8];

	if (fabs(C[0]) < 1E-10)	C[0] = 0;
	if (fabs(C[1]) < 1E-10)	C[1] = 0;
	if (fabs(C[2]) < 1E-10)	C[2] = 0;
	if (fabs(C[3]) < 1E-10)	C[3] = 0;
	if (fabs(C[4]) < 1E-10)	C[4] = 0;
	if (fabs(C[5]) < 1E-10)	C[5] = 0;
	if (fabs(C[6]) < 1E-10)	C[6] = 0;
	if (fabs(C[7]) < 1E-10)	C[7] = 0;
	if (fabs(C[8]) < 1E-10)	C[8] = 0;
}

//LUP求解方程
inline void PMAlignTool::TM_LUP_Solve(double *L, double *U, int *P, double *B, double *LUP, int N)
{
	double *Temp = (double *)calloc(N, sizeof(double));
	for (int Y = 0; Y < N; Y++)
	{
		Temp[Y] = B[P[Y]];
		for (int X = 0; X < Y; X++)
		{
			Temp[Y] = Temp[Y] - L[Y * N + X] * Temp[X];
		}
	}
	//反向替换
	for (int Y = N - 1; Y >= 0; Y--)
	{
		LUP[Y] = Temp[Y];
		for (int X = N - 1; X > Y; X--)
		{
			LUP[Y] = LUP[Y] - U[Y * N + X] * LUP[X];
		}
		LUP[Y] /= U[Y * N + Y];
	}
	std::free(Temp);
}


//LUP求逆(将每列b求出的各列x进行组装)
int PMAlignTool::TM_InvMatrix(double *A, double *Inv, int N)
{
	void *Memory = (void *)calloc((N * N * 3 + 2 * N) * sizeof(double) + N * sizeof(int), 1);
	if (Memory == NULL)	return TM_STATUS_OUTOFMEMORY;

	double *Clone = (double *)Memory;					//	创建矩阵A的副本，注意不能直接用A计算，因为LUP分解算法已将其改变
	double *Inv_Each = Clone + N * N;	//	//矩阵逆的各列
	double *L = Inv_Each + N;
	double *U = L + N * N;
	double *B = U + N * N;
	int *P = (int *)(B + N);

	for (int Y = 0; Y < N; Y++)
	{
		//构造单位阵的每一列
		memset(B, 0, N * sizeof(double));
		B[Y] = 1;

		//每次都需要重新将A复制一份
		memcpy(Clone, A, N * N * sizeof(double));

		if (TM_LUP_Descomposition(Clone, L, U, P, N) != TM_STATUS_OK)	return TM_STATUS_UNKNOWNERROR;

		TM_LUP_Solve(L, U, P, B, Inv_Each, N);

		memcpy(Inv + Y * N, Inv_Each, N * sizeof(double));//将各列拼接起来
	}

	TM_InPlaceTransposeD(Inv, N);//由于现在根据每列B算出的x按行存储，因此需转置

	std::free(Memory);

	return TM_STATUS_OK;
}


//LUP分解
int PMAlignTool::TM_LUP_Descomposition(double *A, double *L, double *U, int *P, int N)
{
	int Row = 0;
	for (int Y = 0; Y < N; Y++)
	{
		P[Y] = Y;
	}
	for (int Y = 0; Y < N - 1; Y++)
	{
		double T = 0.0;
		for (int X = Y; X < N; X++)
		{
			if (fabs(A[X * N + Y]) > T)
			{
				T = fabs(A[X * N + Y]);
				Row = X;
			}
		}
		if (0 == T)
		{
			//	cout << "矩阵奇异，无法计算逆" << endl;
			return TM_STATUS_UNKNOWNERROR;
		}
		//交换P[Y]和P[Row]
		TM_SwapI(P[Y], P[Row]);

		for (int X = 0; X < N; X++)
		{
			//交换A[Y][X]和 A[Row][X]
			TM_SwapD(A[Y * N + X], A[Row * N + X]);
		}

		//以下同LU分解
		double u = A[Y * N + Y], l = 0.0;
		for (int X = Y + 1; X < N; X++)
		{
			l = A[X * N + Y] / u;
			A[X * N + Y] = l;
			for (int k = Y + 1; k < N; k++)
			{
				A[X * N + k] = A[X * N + k] - A[Y * N + k] * l;
			}
		}
	}

	//构造L和U
	for (int Y = 0; Y < N; Y++)
	{
		for (int X = 0; X <= Y; X++)
		{
			if (Y != X)
			{
				L[Y * N + X] = A[Y * N + X];
			}
			else
			{
				L[Y * N + X] = 1;
			}
		}
		for (int k = Y; k < N; k++)
		{
			U[Y * N + k] = A[Y * N + k];
		}
	}
	return TM_STATUS_OK;
}


inline void PMAlignTool::TM_Mul_Matrix3X1(double *A, double *B, double *C)
{
	C[0] = A[0] * B[0] + A[1] * B[1] + A[2] * B[2];
	C[1] = A[3] * B[0] + A[4] * B[1] + A[5] * B[2];
	C[2] = A[6] * B[0] + A[7] * B[1] + A[8] * B[2];
	if (fabs(C[0]) < 1E-10)	C[0] = 0;
	if (fabs(C[1]) < 1E-10)	C[1] = 0;
	if (fabs(C[2]) < 1E-10)	C[2] = 0;
}


int PMAlignTool::TM_SubPixel2D(float CenterX, float CenterY, const float Value[9], float &NewCenterX, float &NewCenterY)
{
	double M[9 * 6], N[6 * 9], MN[6 * 6], InvMN[6 * 6], T[6 * 9], Z[9], Beta[6], XX[9], YY[9];

	XX[0] = CenterX - 1, XX[1] = CenterX, XX[2] = CenterX + 1;
	YY[0] = CenterY - 1, YY[1] = YY[0], YY[2] = YY[0];
	XX[3] = XX[0], XX[4] = XX[1], XX[5] = XX[2];
	YY[3] = CenterY, YY[4] = CenterY, YY[5] = CenterY;
	XX[6] = XX[0], XX[7] = XX[1], XX[8] = XX[2];
	YY[6] = CenterY + 1, YY[7] = YY[6], YY[8] = YY[6];
	M[0] = XX[0] * XX[0], M[1] = YY[0] * YY[0], M[2] = XX[0];	M[3] = YY[0], M[4] = XX[0] * YY[0], M[5] = 1;
	M[6] = XX[1] * XX[1], M[7] = YY[1] * YY[1], M[8] = XX[1];	M[9] = YY[1], M[10] = XX[1] * YY[1], M[11] = 1;
	M[12] = XX[2] * XX[2], M[13] = YY[2] * YY[2], M[14] = XX[2];	M[15] = YY[2], M[16] = XX[2] * YY[2], M[17] = 1;
	M[18] = XX[3] * XX[3], M[19] = YY[3] * YY[3], M[20] = XX[3];	M[21] = YY[3], M[22] = XX[3] * YY[3], M[23] = 1;
	M[24] = XX[4] * XX[4], M[25] = YY[4] * YY[4], M[26] = XX[4];	M[27] = YY[4], M[28] = XX[4] * YY[4], M[29] = 1;
	M[30] = XX[5] * XX[5], M[31] = YY[5] * YY[5], M[32] = XX[5];	M[33] = YY[5], M[34] = XX[5] * YY[5], M[35] = 1;
	M[36] = XX[6] * XX[6], M[37] = YY[6] * YY[6], M[38] = XX[6];	M[39] = YY[6], M[40] = XX[6] * YY[6], M[41] = 1;
	M[42] = XX[7] * XX[7], M[43] = YY[7] * YY[7], M[44] = XX[7];	M[45] = YY[7], M[46] = XX[7] * YY[7], M[47] = 1;
	M[48] = XX[8] * XX[8], M[49] = YY[8] * YY[8], M[50] = XX[8];	M[51] = YY[8], M[52] = XX[8] * YY[8], M[53] = 1;

	Z[0] = Value[0], Z[1] = Value[1], Z[2] = Value[2], Z[3] = Value[3], Z[4] = Value[4];
	Z[5] = Value[5], Z[6] = Value[6], Z[7] = Value[7], Z[8] = Value[8];

	TM_Transpose_Matrix(M, N, 9, 6);
	TM_Mul_Matrix(N, M, MN, 6, 9, 6);
	if (TM_InvMatrix(MN, InvMN, 6) != TM_STATUS_OK) return TM_STATUS_OUTOFMEMORY;
	TM_Mul_Matrix(InvMN, N, T, 6, 6, 9);

	TM_Mul_Matrix(T, Z, Beta, 6, 9, 1);
	double Delta = 4 * Beta[0] * Beta[1] - Beta[4] * Beta[4];
	if (Delta > 0 && Beta[0] < 0)
	{
		NewCenterX = (float)(-(2.0f * Beta[1] * Beta[2] - Beta[3] * Beta[4]) / Delta);
		NewCenterY = (float)(-(2.0f * Beta[0] * Beta[3] - Beta[2] * Beta[4]) / Delta);
	}
	else
	{
		NewCenterX = CenterX;
		NewCenterY = CenterY;
	}
	//
	//NewCenterX += 0.5;
	//NewCenterY += 0.5;
	if (abs(NewCenterX - CenterX) > 1) {
		NewCenterX = CenterX;
	}
	if (abs(NewCenterY - CenterY) > 1) {
		NewCenterY = CenterY;
	}
	//
	return TM_STATUS_OK;
}


//	矩阵转置
inline void PMAlignTool::TM_Transpose_Matrix(double *A, double *B, int M, int N)
{
	for (int Y = 0; Y < N; Y++)
	{
		for (int X = 0; X < M; X++)
		{
			B[Y * M + X] = A[X * N + Y];
		}
	}
}

//	矩阵乘法, A的大小为I*J,B的大小为J*K，C的大小为I*K
inline void PMAlignTool::TM_Mul_Matrix(double *A, double *B, double *C, int I, int J, int K)
{
	for (int Y = 0; Y < I; Y++)
	{
		for (int X = 0; X < K; X++)
		{
			double Temp = 0;
			for (int Z = 0; Z < J; Z++)
			{
				Temp += A[Y * J + Z] * B[Z * K + X];
			}
			if (fabs(Temp) < 1E-10)	Temp = 0;
			C[Y * K + X] = Temp;
		}
	}
}
