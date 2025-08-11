#include"pch.h"
#include"ColorExtractor.h"
#include"LicenseChecker.h"





#ifdef INSCOLOR_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif




extern "C" DLL_API  RUNTYPE CreateColorExtractorToolInstance(ColorExtractorTool*& colortool) {
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
	}
	colortool = new ColorExtractorTool();
	//
	return res;
}


extern "C" DLL_API  void DestroyColorExtractorToolInstance(ColorExtractorTool* colortool) {
	if (colortool != nullptr) {
		delete colortool;
	}
	colortool = nullptr;
}


extern "C" DLL_API  void SetParams_ColorExtractorTool(ColorExtractorTool* colortool, ParamNamesColorExtractor params) {
	//【1】设置输入图像
	return colortool->Setparams(params);
}


extern "C" DLL_API  int SetInputImage_ColorExtractorTool(ColorExtractorTool* colortool, ccInsImage image) {
	//【1】设置输入图像
	return colortool->SetInputImage(image);
}


extern "C" DLL_API  int Run_ColorExtractorTool(ColorExtractorTool* colortool) {
	//
	return colortool->Run();
}




extern "C" DLL_API int GetOverallResult_ColorExtractorTool(ColorExtractorTool* colortool, int& pixelCount, cv::Mat* greyscaleImage, cv::Mat*  colorImage) {
	if (greyscaleImage!=nullptr) {
		colortool->ImageOutputGrey.copyTo(*greyscaleImage);
	}
	if (colorImage!=nullptr) {
		colortool->ImageOutputColor.copyTo(*colorImage);
	}
	pixelCount = colortool->PixelsOutput;
	return true;
}


extern "C" DLL_API int GetGroupResult_ColorExtractorTool(ColorExtractorTool* colortool, int groupIndex, int&  pixelCount, cv::Mat* greyscaleImage, cv::Mat* colorImage) {
	if (groupIndex<0 || groupIndex>=colortool->ColorGroups.size()) {
		return false;
	}
	//
	if (groupIndex<colortool->PixelsOutput_groups.size()) {
		pixelCount = colortool->PixelsOutput_groups[groupIndex];
	}
	else {
		pixelCount = -1;
	}
	//
	if (greyscaleImage!=nullptr) {
		if (groupIndex < colortool->ImageOutputGrey_groups.size()) {
			colortool->ImageOutputGrey_groups[groupIndex].copyTo(*greyscaleImage);
		}
		else {
			cv::Mat temp = cv::Mat(0, 0, CV_8UC1);
			temp.copyTo(*greyscaleImage);
		}
	}
	//
	if (colorImage != nullptr) {
		if (groupIndex < colortool->ImageOutputColor_groups.size()) {
			colortool->ImageOutputColor_groups[groupIndex].copyTo(*colorImage);
		}
		else {
			cv::Mat temp = cv::Mat(0, 0, CV_8UC3);
			temp.copyTo(*colorImage);
		}
	}
	
	//
	return true;
}





extern "C" DLL_API  int GetColorGroupsCount_ColorExtractorTool(ColorExtractorTool* colortool) {
	return colortool->ColorGroups.size();
}





extern "C" DLL_API  int AddColorGroup_ColorExtractorTool(ColorExtractorTool* colortool, int enabled, int sequentially) {
	return colortool->AddColorGroup( enabled,  sequentially);
}



extern "C" DLL_API  int SetColorGroup_ColorExtractorTool(ColorExtractorTool* colortool, int groupIndex, int enabled, int combineColorSequentially) {
	if (groupIndex >= 0 && groupIndex <= colortool->ColorGroups.size() - 1) {
		colortool->ColorGroups[groupIndex].Enabled = enabled;
		colortool->ColorGroups[groupIndex].IfInOrder = combineColorSequentially;
		return true;
	}
	return false;
}



extern "C" DLL_API  void RemoveColorGroup_ColorExtractorTool(ColorExtractorTool* colortool, int index) {
	colortool->DeleteColorGroup(index);
	return;
}


extern "C" DLL_API void RemoveAllColorGroups_ColorExtractorTool(ColorExtractorTool* colortool) {
	colortool->ColorGroups.clear();
	return;
}



extern "C" DLL_API int GetColors_ColorExtractorTool(ColorExtractorTool* colortool, ccInsImage image, ccInsRectangle region, 
	ccInsColorExtractorElement colorParams, int& colorsnum, ccInsColorRGB*& colors) {
	if (image.height > 0 && image.width > 0 && image.channels == 3) {
		cv::Mat imageGetColors = cv::Mat(image.height, image.width, CV_8UC3, image.data, image.stride);
		//
		InsColorExtractorElement inscolorParams;
		inscolorParams.colors.clear();
		inscolorParams.MinimumPixelCount = colorParams.MinimumPixelCount;
		inscolorParams.CombineMethod = colorParams.CombineMethod;
		inscolorParams.Dilation = colorParams.Dilation;
		inscolorParams.Softness = colorParams.Softness;
		inscolorParams.HighlightLineEnabled = colorParams.HighlightLineEnabled;
		inscolorParams.HighlightLineLimit = colorParams.HighlightLineLimit;
		inscolorParams.MatteLineEnabled = colorParams.MatteLineEnabled;
		inscolorParams.MatteLineLimitLow = colorParams.MatteLineLimitLow;
		inscolorParams.MatteLineLimitHigh = colorParams.MatteLineLimitHigh;
		inscolorParams.Enabled = colorParams.Enabled;
		//
		if (colortool->GetColors(inscolorParams, imageGetColors,region)) {
			colorsnum = inscolorParams.colors.size();
			colors = new ccInsColorRGB[colorsnum];
			for (int i = 0; i < colorsnum; i++) {
				colors[i] = inscolorParams.colors[i];
			}
			return 1;
		}
		else {
			colorsnum = 0;
			return 0;
		}
	}
	return 0;
}





extern "C" DLL_API int AddColorElement_ColorExtractorTool(ColorExtractorTool* colortool, int groupIndex, ccInsColorExtractorElement colorElement) {
	InsColorExtractorElement inscolorelement;
	inscolorelement.colors.clear();
	for (int i = 0; i < colorElement.colorsnum; i++) {
		inscolorelement.colors.push_back(colorElement.colors[i]);
	}
	inscolorelement.MinimumPixelCount = colorElement.MinimumPixelCount;
	inscolorelement.CombineMethod = colorElement.CombineMethod;
	inscolorelement.Dilation = colorElement.Dilation;
	inscolorelement.Softness = colorElement.Softness;
	inscolorelement.HighlightLineEnabled = colorElement.HighlightLineEnabled;
	inscolorelement.HighlightLineLimit = colorElement.HighlightLineLimit;
	inscolorelement.MatteLineEnabled = colorElement.MatteLineEnabled;
	inscolorelement.MatteLineLimitLow = colorElement.MatteLineLimitLow;
	inscolorelement.MatteLineLimitHigh = colorElement.MatteLineLimitHigh;
	inscolorelement.Enabled = colorElement.Enabled;
	//
	if (colortool->AddColorElement(groupIndex,  inscolorelement)) {
		return 1;
	}
	else {
		return 0;
	}
}



extern "C" DLL_API int SetColorElement_ColorExtractorTool(ColorExtractorTool* colortool, int groupIndex, int elementIndex, ccInsColorExtractorElement colorElement) {
	InsColorExtractorElement inscolorelement;
	inscolorelement.colors.clear();
	for (int i = 0; i < colorElement.colorsnum; i++) {
		inscolorelement.colors.push_back(colorElement.colors[i]);
	}
	inscolorelement.MinimumPixelCount = colorElement.MinimumPixelCount;
	inscolorelement.CombineMethod = colorElement.CombineMethod;
	inscolorelement.Dilation = colorElement.Dilation;
	inscolorelement.Softness = colorElement.Softness;
	inscolorelement.HighlightLineEnabled = colorElement.HighlightLineEnabled;
	inscolorelement.HighlightLineLimit = colorElement.HighlightLineLimit;
	inscolorelement.MatteLineEnabled = colorElement.MatteLineEnabled;
	inscolorelement.MatteLineLimitLow = colorElement.MatteLineLimitLow;
	inscolorelement.MatteLineLimitHigh = colorElement.MatteLineLimitHigh;
	inscolorelement.Enabled = colorElement.Enabled;
	//
	if (colortool->SetColorElement(groupIndex, elementIndex, inscolorelement)) {
		return 1;
	}
	else {
		return 0;
	}
}







extern "C" DLL_API  void RemoveColorElement_ColorExtractorTool(ColorExtractorTool* colortool, int indexgroup, int indexelement) {
	colortool->DeleteColorElement(indexgroup, indexelement);
	return;
}





extern "C" DLL_API  void RemoveAllColorElements_ColorExtractorTool(ColorExtractorTool* colortool, int groupIndex) {
	if (groupIndex >= 0 && groupIndex <= colortool->ColorGroups.size() - 1) {
		//
		colortool->ColorGroups[groupIndex].ColorExtractorElements.clear();
	}
	return;
}



extern "C" DLL_API  int GetColorElementsCount_ColorExtractorTool(ColorExtractorTool* colortool, int groupIndex) {
	if (groupIndex >= 0 && groupIndex <= colortool->ColorGroups.size() - 1) {
		return colortool->ColorGroups[groupIndex].ColorExtractorElements.size();
	}
	return -1;
}





extern "C" DLL_API  void DeleteColors_ColorExtractorTool(ccInsColorRGB* colors) {
	if (colors!=nullptr) {
		delete[] colors;
	}
	colors = nullptr;
}
