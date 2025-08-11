#include"pch.h"
#include"ColorSegment.h"
#include"LicenseChecker.h"



#ifdef INSCOLOR_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif




extern "C" DLL_API  RUNTYPE CreateColorToolInstance(ColorSegmentTool*& colortool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	colortool = new ColorSegmentTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyColorToolInstance(ColorSegmentTool* colortool) {
	if (colortool != nullptr) {
		delete colortool;
	}
	colortool = nullptr;
}


extern "C" DLL_API  int SetInputImage_ColorTool(ColorSegmentTool* colortool, ccInsImage image) {
	//【1】设置输入图像
	return colortool->SetInputImage(image);
}



extern "C" DLL_API  int GetColorRangesCount_ColorTool(ColorSegmentTool* colortool) {
	return colortool->ColorRanges.size();
}


extern "C" DLL_API  int GetColorRange_ColorTool(ColorSegmentTool* colortool, int index, ccInsColorRange& colorRange) {
	return colortool->VisitColorRange(index, colorRange);
}


extern "C" DLL_API  int SetColorRange_ColorTool(ColorSegmentTool* colortool, int index, ccInsColorRange colorRange) {
	return colortool->SetColorRange(index, colorRange);
}



extern "C" DLL_API  int AddColorRange_ColorTool(ColorSegmentTool* colortool, ccInsColorRange colorRange) {
	return colortool->AddColorRange(colorRange);
}



extern "C" DLL_API  void RemoveColorRange_ColorTool(ColorSegmentTool* colortool, int index) {
	 colortool->DeleteColorRange(index);
	 return;
}




extern "C" DLL_API  void RemoveAllColorRanges_ColorTool(ColorSegmentTool* colortool) {
	 colortool->ClearColorRanges();
	 return;
}



extern "C" DLL_API  int GetProposedColorRangeFromImageRegion_ColorTool(ColorSegmentTool* colortool, 
	ccInsImage image, ccInsRectangle region, int colorSpace,
	ccInsColorRange& colorRange,
	int* histogram256_plane_R_H, double* histogram256_log_plane_R_H,
	int* histogram256_plane_G_S, double* histogram256_log_plane_G_S,
	int* histogram256_plane_B_I, double* histogram256_log_plane_B_I) {


	double planeR_H, planeG_S,  planeB_I;
	int flag =  colortool->GetMeanColorFromImageRegion(region, colorSpace, planeR_H, planeG_S, planeB_I, histogram256_plane_R_H, histogram256_log_plane_R_H,
		histogram256_plane_G_S, histogram256_log_plane_G_S,
		histogram256_plane_B_I, histogram256_log_plane_B_I);
	//
	colorRange.isSelected = 1;
	colorRange.colorSpace = colorSpace;
	//
	colorRange.planeRangeR_H.nominal = planeR_H;
	colorRange.planeRangeR_H.highTolerance = 10;
	colorRange.planeRangeR_H.lowTolerance = -10;
	colorRange.planeRangeR_H.softness = 0;
	//
	colorRange.planeRangeG_S.nominal = planeG_S;
	colorRange.planeRangeG_S.highTolerance = 10;
	colorRange.planeRangeG_S.lowTolerance = -10;
	colorRange.planeRangeG_S.softness = 0;
	//
	colorRange.planeRangeB_I.nominal = planeB_I;
	colorRange.planeRangeB_I.highTolerance = 10;
	colorRange.planeRangeB_I.lowTolerance = -10;
	colorRange.planeRangeB_I.softness = 0;
	//
	return flag;
}



extern "C" DLL_API  int GetMeanColorFromImageRegion_ColorTool(ColorSegmentTool* colortool,
	ccInsRectangle region, int colorSpace, double& planeR_H, double& plane1G_S, double& planeB_I) {
	return colortool->GetMeanColorFromImageRegion(region, colorSpace,  planeR_H,  plane1G_S, planeB_I);
}





extern "C" DLL_API  int Run_ColorTool(ColorSegmentTool* colortool) {
	//
	return colortool->Run();
}



extern "C" DLL_API  int GetResultImage_ColorTool(ColorSegmentTool* colortool, cv::Mat* resultImage) {
	auto& mat = *resultImage;
	colortool->ImageOutputGrey.copyTo(mat);
	return true;
}


extern "C" DLL_API  int GetOverlayImageRGB_ColorTool(ColorSegmentTool* colortool, int overlayColorPlaneR, int overlayColorPlaneG, int overlayColorPlaneB, cv::Mat* overlayImage) {
	cv::Vec3b overlaycolor = { (uchar)max(0,min(255,overlayColorPlaneR)) ,
						   (uchar)max(0,min(255,overlayColorPlaneG)) ,
						   (uchar)max(0,min(255,overlayColorPlaneB)) };
	//
	auto& mat = *overlayImage;
	return colortool->CountImageOutputColor(overlaycolor,mat);
}


