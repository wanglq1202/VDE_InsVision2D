#include "pch.h"
#include "InsBlobConnection.h"
#include"LicenseChecker.h"

#ifdef INSBLOBCONNECTION_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define BlobTOOLDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define BlobTOOLDLL_API __declspec(dllimport)  // 同上
#endif



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】不需要修改的接口函数
extern "C" BlobTOOLDLL_API RUNTYPE CreateBlobConnectionInstance(InsBlobConnection *& blob);

extern "C" BlobTOOLDLL_API void DestroyBlobConnectionInstance(InsBlobConnection *blob);


extern "C" BlobTOOLDLL_API void SetBlobConnectionParameters(InsBlobConnection *blob, ParamNamesBlob paramname);


extern "C" BlobTOOLDLL_API double getProcessingTime(InsBlobConnection *blob);

//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【2】修改后的新接口函数

void DestroyBlobConnectionResultInstance(BlobConnectionResult result);

extern "C" BlobTOOLDLL_API void DestroyBlobConnectionResultsInstance(BlobConnectionResults& results);

extern "C" BlobTOOLDLL_API bool Run(InsBlobConnection *blob, BlobConnectionResults& result, ccInsImage imageinput);

extern "C" BlobTOOLDLL_API bool RunSort(InsBlobConnection *blob, BlobConnectionResults& result, ccInsImage imageinput, Features_Blob sortfeature, int sortflag);

//二值图
extern "C" BlobTOOLDLL_API bool GetSegmentedImage(InsBlobConnection *blob, cv::Mat* outMat);

extern "C" BlobTOOLDLL_API bool GetBlobImage(InsBlobConnection *blob, cv::Mat* outMat);

extern "C" BlobTOOLDLL_API bool GetFeatureValues_double(InsBlobConnection *blob, Features_Blob featurename, double* featurevalues, int& num);

extern "C" BlobTOOLDLL_API bool GetFeatureValues_rect(InsBlobConnection *blob, ccInsRectangle* imageboundingbox, int& num);

extern "C" BlobTOOLDLL_API bool GetFeatureValues_rotatedboundingbox(InsBlobConnection *blob, BoundingboxStyle_Blob boundingboxstyle, ccInsRotatedRect* boundingbox, int& num);

extern "C" BlobTOOLDLL_API bool GetFeatureValues_angleboundingbox(InsBlobConnection *blob, double angleboundingbox, ccInsRotatedRect* boundingbox, int& num);

extern "C" BlobTOOLDLL_API bool GetFeatureValues_outercircle(InsBlobConnection *blob, ccInsCircle* outercircle, int& num);

extern "C" BlobTOOLDLL_API bool GetFeatureValues_innercircle(InsBlobConnection *blob, ccInsCircle* innercircle, int& num);






extern "C" BlobTOOLDLL_API bool GetFeatureValue_double(InsBlobConnection *blob, Features_Blob featurename, int index, double& featurevalues);

extern "C" BlobTOOLDLL_API bool GetFeatureValue_rect(InsBlobConnection *blob, int index, ccInsRectangle& imageboundingbox);

extern "C" BlobTOOLDLL_API bool GetFeatureValue_rotatedboundingbox(InsBlobConnection *blob, BoundingboxStyle_Blob boundingboxstyle, int index, ccInsRotatedRect& boundingbox);

extern "C" BlobTOOLDLL_API bool GetFeatureValue_angleboundingbox(InsBlobConnection *blob, double angleboundingbox, int index, ccInsRotatedRect& boundingbox);


extern "C" BlobTOOLDLL_API bool GetFeatureValue_outercircle(InsBlobConnection *blob, ccInsCircle& outercircle, int& num);

extern "C" BlobTOOLDLL_API bool GetFeatureValue_innercircle(InsBlobConnection *blob, ccInsCircle& innercircle, int& num);



///////////////////////////////////////////设置ROI


//绘制ROI--椭圆
extern "C" BlobTOOLDLL_API bool SetRegion_Ellipse(InsBlobConnection *blob, ccInsEllipse ellipse, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight);

//绘制ROI--点集
extern "C" BlobTOOLDLL_API bool SetRegion_Polygon(InsBlobConnection *blob, ccInsPolygon polygon, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight);





//绘制ROI--矩形
extern "C" BlobTOOLDLL_API bool SetRegion_Rectangle(InsBlobConnection *blob, ccInsRectangle rectangle, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight);



//不启用ROI
extern "C" BlobTOOLDLL_API bool SetRegion_Void(InsBlobConnection *blob, double& maskx, double& masky, double&maskwidth, double& maskheight);



//设置Mask
extern "C" BlobTOOLDLL_API bool SetMaskImage(InsBlobConnection *blob, ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight);
//设置Mask
extern "C" BlobTOOLDLL_API bool SetMaskImageCut(InsBlobConnection *blob, ccInsImage MaskImage, int offsetx, int offsety, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight);









