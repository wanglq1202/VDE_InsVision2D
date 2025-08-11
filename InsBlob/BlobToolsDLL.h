#include "pch.h"
#include "BlobTools.h"

#ifdef INSBLOB_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define BlobTOOLDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define BlobTOOLDLL_API __declspec(dllimport)  // 同上
#endif



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】不需要修改的接口函数
extern "C" BlobTOOLDLL_API void CreateBlobInstance(InsBlob *& blob);


extern "C" BlobTOOLDLL_API void DestroyBlobInstance(InsBlob *blob);



extern "C" BlobTOOLDLL_API void SetBlobParameters(InsBlob *blob, ParamNamesBlob paramname);


extern "C" BlobTOOLDLL_API double getProcessingTime(InsBlob *blob);





//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【2】修改后的新接口函数

extern "C" BlobTOOLDLL_API void DestroyBlobResultInstance(BlobResult *result, int num);




extern "C" BlobTOOLDLL_API void DestroyBlobResultsInstance(BlobResults results);





extern "C" BlobTOOLDLL_API bool Run(InsBlob *blob, BlobResults& result, ccInsImage imageinput);






//二值图
extern "C" BlobTOOLDLL_API bool GetSegmentedImage(InsBlob *blob, Mat* outMat);



//三值图
extern "C" BlobTOOLDLL_API bool GetBlobImage(InsBlob *blob, Mat* outMat);