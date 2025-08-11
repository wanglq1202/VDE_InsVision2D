#include"pch.h"
#include"InsCATLMeasuregaps.h"



#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



///////////////////////////////////////////////////////////////////////////////【1】
extern "C" DLL_API  void CreateCATLMeasuregapsInstance(InsMeasureGaps *& tool);

extern "C" DLL_API  void DestroyCATLMeasuregapsInstance(InsMeasureGaps *tool);

extern "C" DLL_API  bool Run_LocateGapregions(InsMeasureGaps *tool, ccInsImage inputimage, int thresh,
	int unionsize, int areathre, int Ifcountleft, int Ifcountright, cv::Mat* LeftImage, cv::Mat* RightImage,
	ccInsRectangle& LeftROI, ccInsRectangle& RightROI);


extern "C" DLL_API  bool FindParabolaMinimumIndex(float* data, int datasize, int& minIndex);