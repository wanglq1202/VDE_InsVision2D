#include"blobfunctions.h"
#include"BlobApis.h"



extern "C" INSTOOL_API void Getcontours_ins(ccInsImage& ImageThresh, std::vector<std::vector<std::vector<ccInsPointi>>>& contours) {
	GetContoursByRuns_simple_label(ImageThresh, contours);
}




extern "C" INSTOOL_API void Getcontours_ins_assignlabel(ccInsImage& ImageThresh, std::vector<std::vector<ccInsPointi>>& contours,int label) {
	GetContoursByRuns_simple(ImageThresh, contours, label);
}
