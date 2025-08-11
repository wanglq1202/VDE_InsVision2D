#include"pch.h"
#include"PMAlignTool.h"
#include"LicenseChecker.h"


#ifdef TEMPLATEMATCHING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API __declspec(dllimport)  // 同上
#endif

extern "C" DLL_API  RUNTYPE CreatePMAlignToolInstance(PMAlignTool*& tool) {

	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	tool = new PMAlignTool();
	return res;

}


extern "C" DLL_API  void DestroyPMAlignToolInstance(PMAlignTool* tool) {
	if (tool != nullptr) {
		delete tool;
	}
	tool = nullptr;
}



extern "C" DLL_API  void SetTrainParametersPMAlignToolInstance(PMAlignTool* tool, PMAlignToolParameters_train params) {
	return tool->setparameters_train(params);
}



extern "C" DLL_API  void SetRunParametersPMAlignToolInstance(PMAlignTool* tool, PMAlignToolParameters_run params) {
	return tool->setparameters_run(params);
}


extern "C" DLL_API  int IM_Clear_Shape_Model(PMAlignTool* tool) {
	 tool->Clear_Shape_Model();
	 return true;
}



extern "C" DLL_API   int IM_Get_Shape_Model_Contours(PMAlignTool* tool, Shape_Contours& Contours, int Level) {
	return tool->Get_Shape_Model_Contours(Contours, Level);
}

extern "C" DLL_API   int IM_Get_Shape_Model_Params(PMAlignTool* tool, int *NumLevels, float *AngleStart, float *AngleExtent, float *AngleStep, float *ScaleMin, float *ScaleMax, float *ScaleStep, int *LowThreshold, int *HighThreshold, int *Metric, int *MinContrast) {
	return tool->Get_Shape_Model_Params(NumLevels, AngleStart,AngleExtent, AngleStep,ScaleMin, ScaleMax,ScaleStep,LowThreshold, HighThreshold, Metric, MinContrast);
}



extern "C" DLL_API  int IM_Create_Scaled_Shape_Model(PMAlignTool* tool, HBitmap * Template, HBitmap * Mask, int& NumLevels) {
	return tool->Create_Scaled_Shape_Model(Template,  Mask,  NumLevels);

}

extern "C" DLL_API   int IM_Find_Scaled_Shape_Model(PMAlignTool* tool, HBitmap * Src,  int& NumMatches, int& NumLevels, float * Row, float * Column, float * Angle, float * Scale, float * Score) {
	return tool->Find_Scaled_Shape_Model_original(Src, NumMatches, NumLevels,  Row,  Column,  Angle,  Scale,  Score);
}


/*
0:original
1:max
2:max+quick
3:quick
*/
extern "C" DLL_API   int IM_Find_Scaled_Shape_Model_Modeselection(PMAlignTool* tool, HBitmap * Src, int& NumMatches, int& NumLevels, float * Row, float * Column, float * Angle, float * Scale, float * Score,int mode) {
	if (mode==0) {

		return tool->Find_Scaled_Shape_Model_original(Src, NumMatches, NumLevels, Row, Column, Angle, Scale, Score);
	}
	else if(mode == 1) {

		return tool->Find_Scaled_Shape_Model_max(Src, NumMatches, NumLevels, Row, Column, Angle, Scale, Score);
	}
	else if (mode == 2) {

		return tool->Find_Scaled_Shape_Model_quickmax(Src, NumMatches, NumLevels, Row, Column, Angle, Scale, Score);
	}
	else {

		return tool->Find_Scaled_Shape_Model_quick(Src, NumMatches, NumLevels, Row, Column, Angle, Scale, Score);
	}
}



extern "C" DLL_API   int IM_Get_AutoStep(PMAlignTool* tool,  float& anglestepauto, float& scalestepauto) {
	anglestepauto = DEG2RAD(tool->AngleStep_run);
	scalestepauto = tool->ScaleStep_run;
	return true;
}



extern "C" DLL_API   void GetFeatureLength(PMAlignTool* tool, int& FeatureLength) {
	FeatureLength = tool->FeatureLength;
	//FeatureLength = 1;

	return ;
}