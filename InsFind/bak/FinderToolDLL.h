#include"pch.h"
#include "CCaliperGraphics_Ins.h"
#include "MetrologyLineIns.h"
#include "MetrologyCircleIns.h"
#include "MetrologyEllipseIns.h"
#include <thread>



//【5】caliper【visionpro风格】



DLL_API void CreateCaliperInsInstance(CCalipers_Ins *& ccalipergraphic);

DLL_API void DestroyCaliperInsInstance(CCalipers_Ins * ccalipergraphic);


DLL_API void RunCaliperInsTool(CCalipers_Ins * ccalipergraphic, Mat* inImage, ccInsCaliperResult* outResultPtr);


//2023-07-15test
DLL_API bool SetCaliperInsParameters(CCalipers_Ins * ccalipergraphic, ParamNamesCaliper_Ins inParams, std::vector<cv::Vec6d> *inRegions);




//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////
DLL_API void CreateFindLineInsInstance(MetrologyLineIns *& findlinetoolIns);

DLL_API void DestroyFindLineInsInstance(MetrologyLineIns * findlinetoolIns);

// 模拟RunFineLine函数
DLL_API bool RunFindLineTool(MetrologyLineIns * findlinetool, cv::Mat* inImage, ccInsFindLineResult* outResultPtr);


DLL_API bool SetFindLineInsParameters(MetrologyLineIns * findlinetool, ParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> *inRegions);






////////////////////////////////////////////////////////////////////////////////////////////


DLL_API void CreateFindCircleInsInstance(MetrologyCircleIns *& findcircletoolIns);


DLL_API void DestroyFindCircleInsInstance(MetrologyCircleIns * findcircletoolIns);


DLL_API bool RunFindCircleTool(MetrologyCircleIns * findcircletool, cv::Mat* inImage, ccInsFindCircleResult* outResultPtr);



DLL_API bool SetFindCircleInsParameters(MetrologyCircleIns * findcircletoolIns, ParamNamesFindCircle_Ins inParams, std::vector<cv::Vec6d> *inRegions);








////
DLL_API void CreateFindEllipseInsInstance(MetrologyEllipseIns *& findellipsetoolIns);


DLL_API void DestroyFindEllipseInsInstance(MetrologyEllipseIns * findellipsetoolIns);

DLL_API bool SetFindEllipseInsParameters(MetrologyEllipseIns * findellipsetoolIns, ParamNamesFindEllipse_Ins ParamNamesEllipse, ccInsCalipers getcalipers);
