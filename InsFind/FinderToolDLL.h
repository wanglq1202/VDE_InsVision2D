#include"pch.h"
#include "CCaliperGraphics_Ins.h"
#include "MetrologyLineIns.h"
#include "MetrologyCircleIns.h"
#include "MetrologyEllipseIns.h"
#include "MetrologyCornerIns.h"

#include"LicenseChecker.h"
//
#include <thread>


//¡¾1¡¿caliper
DLL_API RUNTYPE CreateCaliperInsInstance(CCalipers_Ins *& ccalipergraphic);
DLL_API void DestroyCaliperInsInstance(CCalipers_Ins * ccalipergraphic);
DLL_API void RunCaliperInsTool(CCalipers_Ins * ccalipergraphic, cv::Mat* inImage, ccInsCaliperResult* outResultPtr);
DLL_API bool SetCaliperInsParameters(CCalipers_Ins * ccalipergraphic, ParamNamesCaliper_Ins inParams, cv::Vec6d& inRegions);
DLL_API bool ccSetCaliperInsParameters(CCalipers_Ins * ccalipergraphic, ccParamNamesCaliper_Ins inParams, cv::Vec6d& inRegions);
DLL_API void ccRunCaliperInsTool(CCalipers_Ins * ccalipergraphic, cv::Mat& inImage, ccInsCaliperResultcc& outResultPtr);



//¡¾2¡¿findline
DLL_API RUNTYPE CreateFindLineInsInstance(MetrologyLineIns *& findlinetoolIns);
DLL_API void DestroyFindLineInsInstance(MetrologyLineIns * findlinetoolIns);
DLL_API bool RunFindLineTool(MetrologyLineIns * findlinetool, cv::Mat* inImage, ccInsFindLineResult* outResultPtr);
DLL_API bool SetFindLineInsParameters(MetrologyLineIns * findlinetool, ParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> *inRegions);
DLL_API bool ccSetFindLineInsParameters(MetrologyLineIns * findlinetool, ccParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> &inRegions);
DLL_API bool ccRunFindLineTool(MetrologyLineIns * findlinetool, cv::Mat& inImage, ccInsFindLineResultcc& outResultPtr);
//
DLL_API bool GetFindLineInsCalipers(ParamNamesFindLine_Ins inParams, std::vector<cv::Vec6d> &CaliperRegions, int Outward);

//¡¾3¡¿findcorner
DLL_API RUNTYPE CreateFindCornerInsInstance(MetrologyCornerIns *& findcornertoolIns);
DLL_API void DestroyFindCornerInsInstance(MetrologyCornerIns * findcornertoolIns);
DLL_API int RunFindCornerTool(MetrologyCornerIns * findcornertoolIns, cv::Mat* inImage, ccInsFindCornerResult* outResultPtr);
DLL_API bool SetFindCornerInsParameters(MetrologyCornerIns * findcornertoolIns, ParamNamesFindCorner_Ins inParams, std::vector<cv::Vec6d> *inRegions_0, std::vector<cv::Vec6d> *inRegions_1);




//¡¾4¡¿findcircle
DLL_API RUNTYPE CreateFindCircleInsInstance(MetrologyCircleIns *& findcircletoolIns);
DLL_API void DestroyFindCircleInsInstance(MetrologyCircleIns * findcircletoolIns);
DLL_API bool RunFindCircleTool(MetrologyCircleIns * findcircletool, cv::Mat* inImage, ccInsFindCircleResult* outResultPtr);
DLL_API bool SetFindCircleInsParameters(MetrologyCircleIns * findcircletoolIns, ParamNamesFindCircle_Ins inParams, std::vector<cv::Vec6d> *inRegions);




//¡¾5¡¿findellipse
DLL_API RUNTYPE CreateFindEllipseInsInstance(MetrologyEllipseIns *& findellipsetoolIns);
DLL_API void DestroyFindEllipseInsInstance(MetrologyEllipseIns * findellipsetoolIns);
DLL_API bool SetFindEllipseInsParameters(MetrologyEllipseIns * findellipsetoolIns, ParamNamesFindEllipse_Ins ParamNamesEllipse, ccInsCalipers getcalipers);
