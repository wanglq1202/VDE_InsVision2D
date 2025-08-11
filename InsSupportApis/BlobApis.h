#pragma once
#include"blobdefine.h"
#include <vector>
using namespace std;


#ifdef _WIN32
#ifdef INSSUPPORTAPIS_EXPORTS        
#define INSTOOL_API __declspec(dllexport)  
#else
#define INSTOOL_API __declspec(dllimport) 
#endif
#else
#define INSTOOL_API
#endif


extern "C" INSTOOL_API void Getcontours_ins(ccInsImage& ImageThresh, std::vector<std::vector<std::vector<ccInsPointi>>>& contours);
extern "C" INSTOOL_API void Getcontours_ins_assignlabel(ccInsImage& ImageThresh, std::vector<std::vector<ccInsPointi>>& contours, int label);