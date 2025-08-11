#include "pch.h"
#include "BlobToolsDLL.h"


//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】不需要修改的接口函数
extern "C" BlobTOOLDLL_API void CreateBlobInstance(InsBlob *& blob)
{
	blob = new InsBlob();
}


extern "C" BlobTOOLDLL_API void DestroyBlobInstance(InsBlob *blob)
{
	if (blob != NULL)
		delete blob;
}




extern "C" BlobTOOLDLL_API void SetBlobParameters(InsBlob *blob, ParamNamesBlob paramname) {
	blob->SetParameters(paramname);
}



extern "C" BlobTOOLDLL_API void  DestroyBlobParametersInstance(ParamNamesBlob paramname) {
	if (paramname.selectFeaturesLow_Blob != NULL) {
		delete[] paramname.selectFeaturesLow_Blob;
		paramname.selectFeaturesLow_Blob = NULL;
	}
	if (paramname.selectFeaturesHigh_Blob != NULL) {
		delete[] paramname.selectFeaturesHigh_Blob;
		paramname.selectFeaturesHigh_Blob = NULL;
	}
	if (paramname.flagFeatures_Blob != NULL) {
		delete[] paramname.flagFeatures_Blob;
		paramname.flagFeatures_Blob = NULL;
	}
	if (paramname.flagCountFeatures_Blob != NULL) {
		delete[] paramname.flagCountFeatures_Blob;
		paramname.flagCountFeatures_Blob = NULL;
	}
	if (paramname.morphologylist_Blob != NULL) {
		delete[] paramname.morphologylist_Blob;
		paramname.morphologylist_Blob = NULL;
	}
}



extern "C" BlobTOOLDLL_API double getProcessingTime(InsBlob *blob) {
	return blob->getProcessingTime();
}





//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【2】修改后的新接口函数

extern "C" BlobTOOLDLL_API void DestroyBlobResultInstance(BlobResult *result, int num) {
	if (result != NULL){
		for (int i = 0; i < num; ++i){
			BlobResult *tmp = result + i;
			if (tmp != NULL){
				if (tmp->Contours != NULL){
					delete[] tmp->Contours;
					tmp->Contours = NULL;
				}
				if (tmp->ChildrenIDFiltered != NULL) {
					delete[] tmp->ChildrenIDFiltered;
					tmp->ChildrenIDFiltered = NULL;
				}
				if (tmp->ChildrenIDUnFiltered != NULL) {
					delete[] tmp->ChildrenIDUnFiltered;
					tmp->ChildrenIDUnFiltered = NULL;
				}
			}
		}
	}
	delete[] result;
	result = NULL;
}




extern "C" BlobTOOLDLL_API void DestroyBlobResultsInstance(BlobResults results) {
	DestroyBlobResultInstance(results.blobresult_filtered, results.blobresult_filtered_nums);
	DestroyBlobResultInstance(results.blobresult_unfiltered, results.blobresult_unfiltered_nums);
}





extern "C" BlobTOOLDLL_API bool Run(InsBlob *blob, BlobResults& result, ccInsImage imageinput) {
	//【1】设置输入图像
	Mat ImageInput = cv::Mat(imageinput.height, imageinput.width, CV_8UC1, imageinput.data, imageinput.stride);
	blob->ImageInputWidth = imageinput.width;
	blob->ImageInputHeight = imageinput.height;
	//

	if (blob->flagMask == 0) {
		//【2】运行函数
		blob->run_nomask(ImageInput);
	}
	else {
		//【2】运行函数
		blob->run_mask(ImageInput);
	}

	//【3】整理处理结果
	result.blobresult_unfiltered_nums = blob->Contours.size();
	result.blobresult_unfiltered = new BlobResult[result.blobresult_unfiltered_nums];
	result.blobresult_filtered_nums = blob->ContoursSelectindex.size();
	result.blobresult_filtered = new BlobResult[result.blobresult_filtered_nums];
	//
	int index = 0;
	for (int i = 0; i < result.blobresult_unfiltered_nums; ++i) {
		//【3-1】
		//[0]
		BlobResult blobresult;
		//[1]
		vector<cv::Point> contour = blob->Contours[i];
		int size = contour.size();
		blobresult.Contours = new MyPoint[size];
		blobresult.NumPoints = size;

		fprintf(stderr, "%x, %d", blobresult.Contours, size);

		for (int j = 0; j < size; ++j)
		{
			blobresult.Contours[j].x = contour[j].x;
			blobresult.Contours[j].y = contour[j].y;
		}
		//[2]
		blobresult.ID = i;
		//[3]
		blobresult.FatherID = blob->FatherIndexes[i];
		//[4][5]
		vector<int> childrenindexsfilted;
		if (blob->ConnectivityLabels[i]) {
			//当前为斑点
			if (blob->BlobsRelation.count(i) == 1) {
				vector<int> childrenindexs = blob->BlobsRelation.find(i)->second;
				blobresult.NumChildrenUnFiltered = childrenindexs.size();
				blobresult.ChildrenIDUnFiltered = new int[childrenindexs.size()];
				for (int j = 0; j < childrenindexs.size();j++) {
					blobresult.ChildrenIDUnFiltered[j] = childrenindexs[j];
					//如果当前子轮廓为被选中，存起
					if (blob->IfSelectedContours[childrenindexs[j]]) {
						childrenindexsfilted.push_back(childrenindexs[j]);
					}
				}
			}
			else {
				blobresult.NumChildrenUnFiltered = 0;
			}
		}
		else {
			//当前为孔
			if (blob->HolesRelation.count(i) == 1) {
				vector<int> childrenindexs = blob->HolesRelation.find(i)->second;
				blobresult.NumChildrenUnFiltered = childrenindexs.size();
				blobresult.ChildrenIDUnFiltered = new int[childrenindexs.size()];
				for (int j = 0; j < childrenindexs.size(); j++) {
					blobresult.ChildrenIDUnFiltered[j] = childrenindexs[j];
					//如果当前子轮廓为被选中，存起
					if (blob->IfSelectedContours[childrenindexs[j]]) {
						childrenindexsfilted.push_back(childrenindexs[j]);
					}
				}
			}
			else {
				blobresult.NumChildrenUnFiltered = 0;
			}
		}
		//[5]
		blobresult.NumChildrenFiltered = childrenindexsfilted.size();
		if (childrenindexsfilted.size()>0) {
			blobresult.ChildrenIDFiltered = new int[childrenindexsfilted.size()];
			for (int j = 0; j < childrenindexsfilted.size();j++) {
				blobresult.ChildrenIDFiltered[j] = childrenindexsfilted[j];
			}
		}
		//[6]
		blobresult.Label = blob->ConnectivityLabels[i];
		//[7]
		blobresult.Area = blob->Areas[i];
		//[9]
		blobresult.CenterOfMassX = blob->Centers[i].x;
		blobresult.CenterOfMassY = blob->Centers[i].y;
		//[9]
		blobresult.Perimeter = blob->Perimeters[i];
		//[10]
		blobresult.ACircularity = blob->ACircularitys[i];
		blobresult.ACircularityRMS = blob->ACircularityRMSs[i];
		//[11]
		blobresult.Angle = DEG2RAD(blob->Rectangle2s[i].angle);
		//[12]
		blobresult.FilteredOut = !(blob->IfSelectedContours[i]);
		//[13]
		blobresult.BoundingBox.x = blob->Rectangle1s[i].x;
		blobresult.BoundingBox.y = blob->Rectangle1s[i].y;
		blobresult.BoundingBox.width = blob->Rectangle1s[i].width;
		blobresult.BoundingBox.height = blob->Rectangle1s[i].height;
		//[14]
		blobresult.RotatedBoundingBox.centerx = blob->Rectangle2s[i].center.x;
		blobresult.RotatedBoundingBox.centery = blob->Rectangle2s[i].center.y;
		blobresult.RotatedBoundingBox.width = blob->Rectangle2s[i].size.width;
		blobresult.RotatedBoundingBox.height = blob->Rectangle2s[i].size.height;
		blobresult.RotatedBoundingBox.angle = DEG2RAD(blob->Rectangle2s[i].angle);
		//[15]预留接口
		blobresult.InertiaMax = blob->InertiaMaxs[i];
		blobresult.InertiaMin = blob->InertiaMins[i];
		blobresult.InertiaX = blob->InertiaXs[i];
		blobresult.InertiaY = blob->InertiaYs[i];
		blobresult.Elongation = blob->Elongations[i];

		//【3-2】
		result.blobresult_unfiltered[i] = blobresult;

		if (blob->IfSelectedContours[i]) {
			result.blobresult_filtered[index] = blobresult;
			index++;
		}
	}
	return true;
}






//二值图
extern "C" BlobTOOLDLL_API bool GetSegmentedImage(InsBlob *blob, Mat* outMat) {
	if (blob->ImageThresh.channels() != 1 || blob->ImageThresh.cols == 0 || blob->ImageThresh.rows == 0) {
		return false;
	}
	auto& mat = *outMat;
	blob->ImageThresh.copyTo(mat);
	return true;
}





//三值图
extern "C" BlobTOOLDLL_API bool GetBlobImage(InsBlob *blob, Mat* outMat) {
	if (blob->ImageThresh.channels() != 1 || blob->ImageThresh.cols == 0 || blob->ImageThresh.rows == 0) {
		return false;
	}
	//

	auto& matBlob = *outMat;
	matBlob = Mat(blob->ImageThresh.size(), blob->ImageThresh.type(),Scalar(128));
	//
	vector<vector<cv::Point>> contoursoutside;
	for (int i = 0; i < blob->Contours.size();i++) {
		//父轮廓索引为-1说明是最外层轮廓
		if (blob->FatherIndexes[i] == -1) {
			contoursoutside.push_back(blob->Contours[i]);
		}
	}
	drawContours(matBlob, contoursoutside, -1, 0, FILLED, 8, noArray(), 2147483647, cv::Point(-blob->offsetMaskCut_x, -blob->offsetMaskCut_y));
	dilate(matBlob, matBlob, blob->elementSquare);
	matBlob += blob->ImageThresh;
	//



	return true;
}