#include "pch.h"
#include "InsBlobConnectionDLL.h"

#ifdef INSBLOBCONNECTION_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define BlobTOOLDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define BlobTOOLDLL_API __declspec(dllimport)  // 同上
#endif



//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【1】不需要修改的接口函数
extern "C" BlobTOOLDLL_API RUNTYPE CreateBlobConnectionInstance(InsBlobConnection *& blob)
{
	RUNTYPE res = LicenseChecker::Have2DLicense();
	if (res != RUNTYPE::Success)
	{
		return res;
     }
	blob = new InsBlobConnection();
	//
	return res;
}


extern "C" BlobTOOLDLL_API void DestroyBlobConnectionInstance(InsBlobConnection *blob)
{
	if (blob != NULL)
		delete blob;
}




extern "C" BlobTOOLDLL_API void SetBlobConnectionParameters(InsBlobConnection *blob, ParamNamesBlob paramname) {
	blob->SetParameters(paramname);
}






extern "C" BlobTOOLDLL_API double getProcessingTime(InsBlobConnection *blob) {
	return blob->getProcessingTime();
}





//////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////////【2】修改后的新接口函数

 void DestroyBlobConnectionResultInstance(BlobConnectionResult result) {
	//【1】销毁连通域数据
	if (result.connectregion.col_informations != nullptr) {
		delete[] result.connectregion.col_informations;
		result.connectregion.col_informations = nullptr;
	}
	if (result.connectregion.col_informations_forrow != nullptr) {
		delete[] result.connectregion.col_informations_forrow;
		result.connectregion.col_informations_forrow = nullptr;
	}
	result.connectregion.rownums = 0;
	//【2】销毁轮廓数据
	if (result.contours.contouroutside.contour != nullptr) {                 //result.contours.contouroutside.contourlength>0 && 
		delete[] result.contours.contouroutside.contour;
		result.contours.contouroutside.contour = nullptr;
	}
	result.contours.contouroutside.contourlength = 0;
	//
	for (int j = 0; j < result.contours.contoursinsidenum; j++) {
		if (result.contours.contourinside[j].contour != nullptr) {            //result.contours.contourinside[j].contourlength > 0 && 
			delete[] result.contours.contourinside[j].contour;
			result.contours.contourinside[j].contour = nullptr;
		}
		result.contours.contourinside[j].contourlength = 0;
	}
	//
	if (result.contours.contourinside != nullptr) {                     //result.contours.contoursinsidenum > 0 && 
		delete[] result.contours.contourinside;
		result.contours.contourinside = nullptr;
	}
	result.contours.contoursinsidenum = 0;
	//
	return;
}




extern "C" BlobTOOLDLL_API void DestroyBlobConnectionResultsInstance(BlobConnectionResults& results) {
	if ( results.blobresult_unfiltered != nullptr) {
		for (int i = 0; i < results.blobresult_unfiltered_nums; i++) {
			DestroyBlobConnectionResultInstance(results.blobresult_unfiltered[i]);
		}
		delete[] results.blobresult_unfiltered;
		results.blobresult_unfiltered = nullptr;
		results.blobresult_unfiltered_nums = 0;
	}
	if (results.blobresult_filtered != nullptr) {
		delete[] results.blobresult_filtered;
		results.blobresult_filtered = nullptr;
		results.blobresult_filtered_nums = 0;
	}
	//
	results.blobresult_unfiltered_nums = 0;
	results.blobresult_filtered_nums = 0;
	return;






	//if (results.blobresult_unfiltered != nullptr) {
	//	for (int i = 0; i < results.blobresult_unfiltered_nums; i++) {
	//		DestroyBlobConnectionResultInstance(results.blobresult_unfiltered[i]);
	//	}
	//	delete[] results.blobresult_unfiltered;
	//	results.blobresult_unfiltered = nullptr;
	//}
	//if (results.blobresult_filtered != nullptr) {
	//	//for (int i = 0; i < results.blobresult_filtered_nums; i++) {
	//	//	DestroyBlobConnectionResultInstance(results.blobresult_filtered[i]);
	//	//}
	//	delete[] results.blobresult_filtered;
	//	results.blobresult_filtered = nullptr;
	//}
	//return;
}


extern "C" BlobTOOLDLL_API void DestroyBlobConnectionResults_RoisInstance(BlobConnectionResults*& results,int resultnums) {
	if (resultnums > 0 && results != nullptr) {
		for (int i = 0; i < resultnums; i++) {
			DestroyBlobConnectionResultsInstance(results[i]);
		}
		delete[] results;
		results = nullptr;
	}
	return;
}



extern "C" BlobTOOLDLL_API bool Run(InsBlobConnection *blob, BlobConnectionResults& result, ccInsImage imageinput) {
	{
		//【1】设置输入图像
		cv::Mat ImageInput;
		if (blob->InputDepth==0) {
			ImageInput = cv::Mat(imageinput.height, imageinput.width, CV_8UC1, imageinput.data, imageinput.stride);
		}
		else {
			ImageInput = cv::Mat(imageinput.height, imageinput.width, CV_16UC1, imageinput.data, imageinput.stride);
		}
		//
		blob->ImageInputWidth = imageinput.width;
		blob->ImageInputHeight = imageinput.height;
		//【2】运行函数
		if (blob->flagMask == 0) {
			blob->run_nomask(ImageInput);
		}
		else {
			blob->run_mask(ImageInput);
		}







		//【3】整理处理结果
		int contoursize = blob->connectionsMinAreaConfine.size();
		result.blobresult_unfiltered_nums = blob->connectionsMinAreaConfine.size();
		result.blobresult_unfiltered = new BlobConnectionResult[result.blobresult_unfiltered_nums];
		result.blobresult_filtered_nums = blob->ContoursSelectindex.size();
		result.blobresult_filtered = new BlobConnectionResult[result.blobresult_filtered_nums];
		//
		vector<int> indexesoffiltersresult = sort_indexes_de(blob->Areas);
		//
		int index = 0;
		for (int i0 = 0; i0 < result.blobresult_unfiltered_nums; ++i0) {
			//
			int i = indexesoffiltersresult[i0];
			//【3-1】
			//[0]
			BlobConnectionResult blobresult;
			//[1]
			blobresult.connectregion.rowstart = 0;
			blobresult.connectregion.rownums = 0;
			blobresult.connectregion.col_informations_forrow = nullptr;
			blobresult.connectregion.col_informations = nullptr;
			blobresult.connectregion.rowstart = blob->connectionsMinAreaConfine[i].rowstart;
			blobresult.connectregion.rownums = blob->connectionsMinAreaConfine[i].rowend - blob->connectionsMinAreaConfine[i].rowstart + 1;
			blobresult.connectregion.col_informations_forrow = new int[blobresult.connectregion.rownums];
			//【此处给连通域打包，暂时屏蔽掉】
			int countlength = 0;
			//for (int j = 0; j < blob->connectionsMinAreaConfine[i].col_informations.size(); j++) {
			//	blobresult.connectregion.col_informations_forrow[j] = blob->connectionsMinAreaConfine[i].col_informations[j].size();
			//	countlength += blob->connectionsMinAreaConfine[i].col_informations[j].size();
			//}
			//blobresult.connectregion.col_informations = new int[countlength];
			//countlength = 0;
			//for (int j = 0; j < blob->connectionsMinAreaConfine[i].col_informations.size(); j++) {
			//	for (int k = 0; k < blob->connectionsMinAreaConfine[i].col_informations[j].size(); k++) {
			//		blobresult.connectregion.col_informations[countlength] = blob->connectionsMinAreaConfine[i].col_informations[j][k];
			//		countlength++;
			//	}
			//}
			//[2]
			blobresult.contours = blob->contoursMinAreaConfine[i];
			//[3]
			blobresult.ID = i;
			//[4-0]
			if (blob->Areas.size() == contoursize) {
				blobresult.Area = blob->Areas[i];
			}
			else {
				blobresult.Area = 0;
			}
			//[4-1]
			if (blob->Perimeters.size() == contoursize) {
				blobresult.Perimeter = blob->Perimeters[i];
			}
			else {
				blobresult.Perimeter = 0;
			}
			//[4-2]
			if (blob->NumHoles.size() == contoursize) {
				blobresult.NumHoles = blob->NumHoles[i];
			}
			else {
				blobresult.NumHoles = 0;
			}
			//[4-3]
			if (blob->CenterMassXs.size() == contoursize) {
				blobresult.CenterMassX = blob->CenterMassXs[i];
				blobresult.CenterMassY = blob->CenterMassYs[i];
			}
			else {
				blobresult.CenterMassX = 0;
				blobresult.CenterMassY = 0;
			}
			//[4-4]
			if (blob->InertiaMaxs.size() == contoursize) {
				blobresult.InertiaMax = blob->InertiaMaxs[i];
				blobresult.InertiaMin = blob->InertiaMins[i];
				blobresult.InertiaX = blob->InertiaXs[i];
				blobresult.InertiaY = blob->InertiaYs[i];
				blobresult.Elongation = blob->Elongations[i];
			}
			else {
				blobresult.InertiaMax = 0;
				blobresult.InertiaMin = 0;
				blobresult.InertiaX = 0;
				blobresult.InertiaY = 0;
				blobresult.Elongation = 0;
			}
			//[4-5]
			if (blob->ACircularitys.size() == contoursize) {
				blobresult.ACircularity = blob->ACircularitys[i];
			}
			else {
				blobresult.ACircularity = 0;
			}
			//[4-6]
			if (blob->ACircularityRMSs.size() == contoursize) {
				blobresult.ACircularityRMS = blob->ACircularityRMSs[i];
			}
			else {
				blobresult.ACircularityRMS = 0;
			}
			//[4-7]
			if (blob->ImageBoundingBoxes.size() == contoursize) {
				blobresult.ImageBoundingBox.X = blob->ImageBoundingBoxes[i].x;
				blobresult.ImageBoundingBox.Y = blob->ImageBoundingBoxes[i].y;
				blobresult.ImageBoundingBox.Width = blob->ImageBoundingBoxes[i].width;
				blobresult.ImageBoundingBox.Height = blob->ImageBoundingBoxes[i].height;
				//
				blobresult.ImageBoundCenterX = blob->ImageBoundCenterXs[i];
				blobresult.ImageBoundCenterY = blob->ImageBoundCenterYs[i];
				blobresult.ImageBoundMinX = blob->ImageBoundMinXs[i];
				blobresult.ImageBoundMaxX = blob->ImageBoundMaxXs[i];
				blobresult.ImageBoundMinY = blob->ImageBoundMinYs[i];
				blobresult.ImageBoundMaxY = blob->ImageBoundMaxYs[i];
				blobresult.ImageBoundWidth = blob->ImageBoundWidths[i];
				blobresult.ImageBoundHeight = blob->ImageBoundHeights[i];
				blobresult.ImageBoundAspect = blob->ImageBoundAspects[i];
			}
			else {
				blobresult.ImageBoundingBox.X = 0;
				blobresult.ImageBoundingBox.Y = 0;
				blobresult.ImageBoundingBox.Width = 0;
				blobresult.ImageBoundingBox.Height = 0;
				//
				blobresult.ImageBoundCenterX = 0;
				blobresult.ImageBoundCenterY = 0;
				blobresult.ImageBoundMinX = 0;
				blobresult.ImageBoundMaxX = 0;
				blobresult.ImageBoundMinY = 0;
				blobresult.ImageBoundMaxY = 0;
				blobresult.ImageBoundWidth = 0;
				blobresult.ImageBoundHeight = 0;
				blobresult.ImageBoundAspect = 0;
			}
			//[4-8]
			if (blob->BoundingBoxes.size() == contoursize) {
				blobresult.BoundingBox.CenterX = blob->BoundingBoxes[i].center.x;
				blobresult.BoundingBox.CenterY = blob->BoundingBoxes[i].center.y;
				blobresult.BoundingBox.SideXLength = blob->BoundingBoxes[i].size.width;
				blobresult.BoundingBox.SideYLength = blob->BoundingBoxes[i].size.height;
				blobresult.BoundingBox.Rotation = (blob->BoundingBoxes[i].angle);
				//
				blobresult.BoundCenterX = blob->BoundCenterXs[i];
				blobresult.BoundCenterY = blob->BoundCenterYs[i];
				blobresult.BoundWidth = blob->BoundWidths[i];
				blobresult.BoundHeight = blob->BoundHeights[i];
				blobresult.BoundAspect = blob->BoundAspects[i];
			}
			else {
				blobresult.BoundingBox.CenterX = 0;
				blobresult.BoundingBox.CenterY = 0;
				blobresult.BoundingBox.SideXLength = 0;
				blobresult.BoundingBox.SideYLength = 0;
				blobresult.BoundingBox.Rotation = 0;
				//
				blobresult.BoundCenterX = 0;
				blobresult.BoundCenterY = 0;
				blobresult.BoundWidth = 0;
				blobresult.BoundHeight = 0;
				blobresult.BoundAspect = 0;
			}
			//[4-9]
			if (blob->MinAreaBoundingBoxes.size() == contoursize) {
				blobresult.MinAreaBoundingBox.CenterX = blob->MinAreaBoundingBoxes[i].center.x;
				blobresult.MinAreaBoundingBox.CenterY = blob->MinAreaBoundingBoxes[i].center.y;
				blobresult.MinAreaBoundingBox.SideXLength = blob->MinAreaBoundingBoxes[i].size.width;
				blobresult.MinAreaBoundingBox.SideYLength = blob->MinAreaBoundingBoxes[i].size.height;
				blobresult.MinAreaBoundingBox.Rotation = (blob->MinAreaBoundingBoxes[i].angle);
				//
				blobresult.MinAreaBoundCenterX = blob->MinAreaBoundCenterXs[i];
				blobresult.MinAreaBoundCenterY = blob->MinAreaBoundCenterYs[i];
				blobresult.MinAreaBoundWidth = blob->MinAreaBoundWidths[i];
				blobresult.MinAreaBoundHeight = blob->MinAreaBoundHeights[i];
				blobresult.MinAreaBoundAspect = blob->MinAreaBoundAspects[i];
			}
			else {
				blobresult.MinAreaBoundingBox.CenterX = 0;
				blobresult.MinAreaBoundingBox.CenterY = 0;
				blobresult.MinAreaBoundingBox.SideXLength = 0;
				blobresult.MinAreaBoundingBox.SideYLength = 0;
				blobresult.MinAreaBoundingBox.Rotation = 0;
				//
				blobresult.MinAreaBoundCenterX = 0;
				blobresult.MinAreaBoundCenterY = 0;
				blobresult.MinAreaBoundWidth = 0;
				blobresult.MinAreaBoundHeight = 0;
				blobresult.MinAreaBoundAspect = 0;
			}
			//[4-9]
			if (blob->PrincipalBoundingBoxes.size() == contoursize) {
				blobresult.PrincipalBoundingBox.CenterX = blob->PrincipalBoundingBoxes[i].center.x;
				blobresult.PrincipalBoundingBox.CenterY = blob->PrincipalBoundingBoxes[i].center.y;
				blobresult.PrincipalBoundingBox.SideXLength = blob->PrincipalBoundingBoxes[i].size.width;
				blobresult.PrincipalBoundingBox.SideYLength = blob->PrincipalBoundingBoxes[i].size.height;
				blobresult.PrincipalBoundingBox.Rotation = (blob->PrincipalBoundingBoxes[i].angle);
				//
				blobresult.PrincipalBoundCenterX = blob->PrincipalBoundCenterXs[i];
				blobresult.PrincipalBoundCenterY = blob->PrincipalBoundCenterYs[i];
				blobresult.PrincipalBoundWidth = blob->PrincipalBoundWidths[i];
				blobresult.PrincipalBoundHeight = blob->PrincipalBoundHeights[i];
				blobresult.PrincipalBoundAspect = blob->PrincipalBoundAspects[i];
				blobresult.Angle = (blob->Angles[i]);
			}
			else {
				blobresult.PrincipalBoundingBox.CenterX = 0;
				blobresult.PrincipalBoundingBox.CenterY = 0;
				blobresult.PrincipalBoundingBox.SideXLength = 0;
				blobresult.PrincipalBoundingBox.SideYLength = 0;
				blobresult.PrincipalBoundingBox.Rotation = 0;
				//
				blobresult.PrincipalBoundCenterX = 0;
				blobresult.PrincipalBoundCenterY = 0;
				blobresult.PrincipalBoundWidth = 0;
				blobresult.PrincipalBoundHeight = 0;
				blobresult.PrincipalBoundAspect = 0;
				blobresult.Angle = 0;
			}
			//[4-10]
			blobresult.FilteredOut = !(blob->IfSelectedContours[i]);

			//【3-2】
			result.blobresult_unfiltered[i0] = blobresult;

			//【3-3】
			if (blob->IfSelectedContours[i]) {
				result.blobresult_filtered[index] = blobresult;
				index++;
			}
		}


		////【测试代码：解析结果轮廓】
		////[1]解析blobresult_unfiltered
		//Mat matdisplayunfilterd(ImageInput.size(), ImageInput.type(),Scalar(0));
		//for (int i = 0; i < result.blobresult_unfiltered_nums; ++i) {
		//	//
		//	vector <vector<cv::Point>> contoursinside;
		//	for (int j = 0; j < result.blobresult_unfiltered[i].contours.contoursinsidenum; j++) {
		//		vector<cv::Point> contourtemp;
		//		for (int k = 0; k < result.blobresult_unfiltered[i].contours.contourinside[j].contourlength; k++) {
		//			contourtemp.emplace_back(result.blobresult_unfiltered[i].contours.contourinside[j].contour[k].X, result.blobresult_unfiltered[i].contours.contourinside[j].contour[k].Y);
		//		}
		//		contoursinside.push_back(contourtemp);
		//	}
		//	//
		//	vector<cv::Point> contouroutside;
		//	for (int j = 0; j < result.blobresult_unfiltered[i].contours.contouroutside.contourlength; j++) {
		//		contouroutside.emplace_back(result.blobresult_unfiltered[i].contours.contouroutside.contour[j].X, result.blobresult_unfiltered[i].contours.contouroutside.contour[j].Y);
		//	}
		//	//
		//	contoursinside.push_back(contouroutside);
		//	drawContours(matdisplayunfilterd, contoursinside, -1, i % 10 + 1, 1, 8);
		//}
		////[2]解析blobresult_filtered
		//Mat matdisplayfilterd(ImageInput.size(), ImageInput.type(), Scalar(0));
		//for (int i = 0; i < result.blobresult_filtered_nums; ++i) {
		//	//
		//	vector <vector<cv::Point>> contoursinside;
		//	for (int j = 0; j < result.blobresult_filtered[i].contours.contoursinsidenum; j++) {
		//		vector<cv::Point> contourtemp;
		//		for (int k = 0; k < result.blobresult_filtered[i].contours.contourinside[j].contourlength; k++) {
		//			contourtemp.emplace_back(result.blobresult_filtered[i].contours.contourinside[j].contour[k].X, result.blobresult_filtered[i].contours.contourinside[j].contour[k].Y);
		//		}
		//		contoursinside.push_back(contourtemp);
		//	}
		//	//
		//	vector<cv::Point> contouroutside;
		//	for (int j = 0; j < result.blobresult_filtered[i].contours.contouroutside.contourlength; j++) {
		//		contouroutside.emplace_back(result.blobresult_filtered[i].contours.contouroutside.contour[j].X, result.blobresult_filtered[i].contours.contouroutside.contour[j].Y);
		//	}
		//	//
		//	contoursinside.push_back(contouroutside);
		//	drawContours(matdisplayfilterd, contoursinside, -1, i % 10 + 1, 1, 8);
		//}


	}



	//DestroyBlobConnectionResultsInstance(result);

	return true;
}





//
//extern "C" BlobTOOLDLL_API bool Run_Rois(InsBlobConnection *blob, BlobConnectionResults*& results, ccInsImage imageinput) {
//
//	//【1】设置输入图像
//	cv::Mat ImageInput;
//	if (blob->InputDepth == 0) {
//		ImageInput = cv::Mat(imageinput.height, imageinput.width, CV_8UC1, imageinput.data, imageinput.stride);
//	}
//	else {
//		ImageInput = cv::Mat(imageinput.height, imageinput.width, CV_16UC1, imageinput.data, imageinput.stride);
//	}
//	//
//	blob->ImageInputWidth = imageinput.width;
//	blob->ImageInputHeight = imageinput.height;
//	//
//	results = new BlobConnectionResults[blob->maskrects.size()];
//	//
//	for (int index_roi = 0; index_roi < blob->maskrects.size(); index_roi++) {
//		BlobConnectionResults& result = results[index_roi];
//		//
//		blob->maskrect = blob->maskrects[index_roi];
//		blob->ImageMaskCut = blob->ImageMaskCuts[index_roi];
//		blob->offsetMaskCut_x = blob->offsetMaskCut_xs[index_roi];
//		blob->offsetMaskCut_y = blob->offsetMaskCut_ys[index_roi];
//		blob->flagMask = blob->flagMasks[index_roi];
//		//
//		//【2】运行函数
//		if (blob->flagMask == 0) {
//			blob->run_nomask(ImageInput);
//		}
//		else {
//			blob->run_mask(ImageInput);
//		}
//
//		//【3】整理处理结果
//		int contoursize = blob->connectionsMinAreaConfine.size();
//		result.blobresult_unfiltered_nums = blob->connectionsMinAreaConfine.size();
//		result.blobresult_unfiltered = new BlobConnectionResult[result.blobresult_unfiltered_nums];
//		result.blobresult_filtered_nums = blob->ContoursSelectindex.size();
//		result.blobresult_filtered = new BlobConnectionResult[result.blobresult_filtered_nums];
//		//
//		vector<int> indexesoffiltersresult = sort_indexes_de(blob->Areas);
//		//
//		int index = 0;
//		for (int i0 = 0; i0 < result.blobresult_unfiltered_nums; ++i0) {
//			//
//			int i = indexesoffiltersresult[i0];
//			//【3-1】
//			//[0]
//			BlobConnectionResult blobresult;
//			//[1]
//			blobresult.connectregion.rowstart = 0;
//			blobresult.connectregion.rownums = 0;
//			blobresult.connectregion.col_informations_forrow = nullptr;
//			blobresult.connectregion.col_informations = nullptr;
//			blobresult.connectregion.rowstart = blob->connectionsMinAreaConfine[i].rowstart;
//			blobresult.connectregion.rownums = blob->connectionsMinAreaConfine[i].rowend - blob->connectionsMinAreaConfine[i].rowstart + 1;
//			blobresult.connectregion.col_informations_forrow = new int[blobresult.connectregion.rownums];
//			//【此处给连通域打包，暂时屏蔽掉】
//			int countlength = 0;
//			//for (int j = 0; j < blob->connectionsMinAreaConfine[i].col_informations.size(); j++) {
//			//	blobresult.connectregion.col_informations_forrow[j] = blob->connectionsMinAreaConfine[i].col_informations[j].size();
//			//	countlength += blob->connectionsMinAreaConfine[i].col_informations[j].size();
//			//}
//			//blobresult.connectregion.col_informations = new int[countlength];
//			//countlength = 0;
//			//for (int j = 0; j < blob->connectionsMinAreaConfine[i].col_informations.size(); j++) {
//			//	for (int k = 0; k < blob->connectionsMinAreaConfine[i].col_informations[j].size(); k++) {
//			//		blobresult.connectregion.col_informations[countlength] = blob->connectionsMinAreaConfine[i].col_informations[j][k];
//			//		countlength++;
//			//	}
//			//}
//			//[2]
//			blobresult.contours = blob->contoursMinAreaConfine[i];
//			//[3]
//			blobresult.ID = i;
//			//[4-0]
//			if (blob->Areas.size() == contoursize) {
//				blobresult.Area = blob->Areas[i];
//			}
//			else {
//				blobresult.Area = 0;
//			}
//			//[4-1]
//			if (blob->Perimeters.size() == contoursize) {
//				blobresult.Perimeter = blob->Perimeters[i];
//			}
//			else {
//				blobresult.Perimeter = 0;
//			}
//			//[4-2]
//			if (blob->NumHoles.size() == contoursize) {
//				blobresult.NumHoles = blob->NumHoles[i];
//			}
//			else {
//				blobresult.NumHoles = 0;
//			}
//			//[4-3]
//			if (blob->CenterMassXs.size() == contoursize) {
//				blobresult.CenterMassX = blob->CenterMassXs[i];
//				blobresult.CenterMassY = blob->CenterMassYs[i];
//			}
//			else {
//				blobresult.CenterMassX = 0;
//				blobresult.CenterMassY = 0;
//			}
//			//[4-4]
//			if (blob->InertiaMaxs.size() == contoursize) {
//				blobresult.InertiaMax = blob->InertiaMaxs[i];
//				blobresult.InertiaMin = blob->InertiaMins[i];
//				blobresult.InertiaX = blob->InertiaXs[i];
//				blobresult.InertiaY = blob->InertiaYs[i];
//				blobresult.Elongation = blob->Elongations[i];
//			}
//			else {
//				blobresult.InertiaMax = 0;
//				blobresult.InertiaMin = 0;
//				blobresult.InertiaX = 0;
//				blobresult.InertiaY = 0;
//				blobresult.Elongation = 0;
//			}
//			//[4-5]
//			if (blob->ACircularitys.size() == contoursize) {
//				blobresult.ACircularity = blob->ACircularitys[i];
//			}
//			else {
//				blobresult.ACircularity = 0;
//			}
//			//[4-6]
//			if (blob->ACircularityRMSs.size() == contoursize) {
//				blobresult.ACircularityRMS = blob->ACircularityRMSs[i];
//			}
//			else {
//				blobresult.ACircularityRMS = 0;
//			}
//			//[4-7]
//			if (blob->ImageBoundingBoxes.size() == contoursize) {
//				blobresult.ImageBoundingBox.X = blob->ImageBoundingBoxes[i].x;
//				blobresult.ImageBoundingBox.Y = blob->ImageBoundingBoxes[i].y;
//				blobresult.ImageBoundingBox.Width = blob->ImageBoundingBoxes[i].width;
//				blobresult.ImageBoundingBox.Height = blob->ImageBoundingBoxes[i].height;
//				//
//				blobresult.ImageBoundCenterX = blob->ImageBoundCenterXs[i];
//				blobresult.ImageBoundCenterY = blob->ImageBoundCenterYs[i];
//				blobresult.ImageBoundMinX = blob->ImageBoundMinXs[i];
//				blobresult.ImageBoundMaxX = blob->ImageBoundMaxXs[i];
//				blobresult.ImageBoundMinY = blob->ImageBoundMinYs[i];
//				blobresult.ImageBoundMaxY = blob->ImageBoundMaxYs[i];
//				blobresult.ImageBoundWidth = blob->ImageBoundWidths[i];
//				blobresult.ImageBoundHeight = blob->ImageBoundHeights[i];
//				blobresult.ImageBoundAspect = blob->ImageBoundAspects[i];
//			}
//			else {
//				blobresult.ImageBoundingBox.X = 0;
//				blobresult.ImageBoundingBox.Y = 0;
//				blobresult.ImageBoundingBox.Width = 0;
//				blobresult.ImageBoundingBox.Height = 0;
//				//
//				blobresult.ImageBoundCenterX = 0;
//				blobresult.ImageBoundCenterY = 0;
//				blobresult.ImageBoundMinX = 0;
//				blobresult.ImageBoundMaxX = 0;
//				blobresult.ImageBoundMinY = 0;
//				blobresult.ImageBoundMaxY = 0;
//				blobresult.ImageBoundWidth = 0;
//				blobresult.ImageBoundHeight = 0;
//				blobresult.ImageBoundAspect = 0;
//			}
//			//[4-8]
//			if (blob->BoundingBoxes.size() == contoursize) {
//				blobresult.BoundingBox.CenterX = blob->BoundingBoxes[i].center.x;
//				blobresult.BoundingBox.CenterY = blob->BoundingBoxes[i].center.y;
//				blobresult.BoundingBox.SideXLength = blob->BoundingBoxes[i].size.width;
//				blobresult.BoundingBox.SideYLength = blob->BoundingBoxes[i].size.height;
//				blobresult.BoundingBox.Rotation = (blob->BoundingBoxes[i].angle);
//				//
//				blobresult.BoundCenterX = blob->BoundCenterXs[i];
//				blobresult.BoundCenterY = blob->BoundCenterYs[i];
//				blobresult.BoundWidth = blob->BoundWidths[i];
//				blobresult.BoundHeight = blob->BoundHeights[i];
//				blobresult.BoundAspect = blob->BoundAspects[i];
//			}
//			else {
//				blobresult.BoundingBox.CenterX = 0;
//				blobresult.BoundingBox.CenterY = 0;
//				blobresult.BoundingBox.SideXLength = 0;
//				blobresult.BoundingBox.SideYLength = 0;
//				blobresult.BoundingBox.Rotation = 0;
//				//
//				blobresult.BoundCenterX = 0;
//				blobresult.BoundCenterY = 0;
//				blobresult.BoundWidth = 0;
//				blobresult.BoundHeight = 0;
//				blobresult.BoundAspect = 0;
//			}
//			//[4-9]
//			if (blob->MinAreaBoundingBoxes.size() == contoursize) {
//				blobresult.MinAreaBoundingBox.CenterX = blob->MinAreaBoundingBoxes[i].center.x;
//				blobresult.MinAreaBoundingBox.CenterY = blob->MinAreaBoundingBoxes[i].center.y;
//				blobresult.MinAreaBoundingBox.SideXLength = blob->MinAreaBoundingBoxes[i].size.width;
//				blobresult.MinAreaBoundingBox.SideYLength = blob->MinAreaBoundingBoxes[i].size.height;
//				blobresult.MinAreaBoundingBox.Rotation = (blob->MinAreaBoundingBoxes[i].angle);
//				//
//				blobresult.MinAreaBoundCenterX = blob->MinAreaBoundCenterXs[i];
//				blobresult.MinAreaBoundCenterY = blob->MinAreaBoundCenterYs[i];
//				blobresult.MinAreaBoundWidth = blob->MinAreaBoundWidths[i];
//				blobresult.MinAreaBoundHeight = blob->MinAreaBoundHeights[i];
//				blobresult.MinAreaBoundAspect = blob->MinAreaBoundAspects[i];
//			}
//			else {
//				blobresult.MinAreaBoundingBox.CenterX = 0;
//				blobresult.MinAreaBoundingBox.CenterY = 0;
//				blobresult.MinAreaBoundingBox.SideXLength = 0;
//				blobresult.MinAreaBoundingBox.SideYLength = 0;
//				blobresult.MinAreaBoundingBox.Rotation = 0;
//				//
//				blobresult.MinAreaBoundCenterX = 0;
//				blobresult.MinAreaBoundCenterY = 0;
//				blobresult.MinAreaBoundWidth = 0;
//				blobresult.MinAreaBoundHeight = 0;
//				blobresult.MinAreaBoundAspect = 0;
//			}
//			//[4-9]
//			if (blob->PrincipalBoundingBoxes.size() == contoursize) {
//				blobresult.PrincipalBoundingBox.CenterX = blob->PrincipalBoundingBoxes[i].center.x;
//				blobresult.PrincipalBoundingBox.CenterY = blob->PrincipalBoundingBoxes[i].center.y;
//				blobresult.PrincipalBoundingBox.SideXLength = blob->PrincipalBoundingBoxes[i].size.width;
//				blobresult.PrincipalBoundingBox.SideYLength = blob->PrincipalBoundingBoxes[i].size.height;
//				blobresult.PrincipalBoundingBox.Rotation = (blob->PrincipalBoundingBoxes[i].angle);
//				//
//				blobresult.PrincipalBoundCenterX = blob->PrincipalBoundCenterXs[i];
//				blobresult.PrincipalBoundCenterY = blob->PrincipalBoundCenterYs[i];
//				blobresult.PrincipalBoundWidth = blob->PrincipalBoundWidths[i];
//				blobresult.PrincipalBoundHeight = blob->PrincipalBoundHeights[i];
//				blobresult.PrincipalBoundAspect = blob->PrincipalBoundAspects[i];
//				blobresult.Angle = (blob->Angles[i]);
//			}
//			else {
//				blobresult.PrincipalBoundingBox.CenterX = 0;
//				blobresult.PrincipalBoundingBox.CenterY = 0;
//				blobresult.PrincipalBoundingBox.SideXLength = 0;
//				blobresult.PrincipalBoundingBox.SideYLength = 0;
//				blobresult.PrincipalBoundingBox.Rotation = 0;
//				//
//				blobresult.PrincipalBoundCenterX = 0;
//				blobresult.PrincipalBoundCenterY = 0;
//				blobresult.PrincipalBoundWidth = 0;
//				blobresult.PrincipalBoundHeight = 0;
//				blobresult.PrincipalBoundAspect = 0;
//				blobresult.Angle = 0;
//			}
//			//[4-10]
//			blobresult.FilteredOut = !(blob->IfSelectedContours[i]);
//
//			//【3-2】
//			result.blobresult_unfiltered[i0] = blobresult;
//
//			//【3-3】
//			if (blob->IfSelectedContours[i]) {
//				result.blobresult_filtered[index] = blobresult;
//				index++;
//			}
//		}
//	}
//	return true;
//}








extern "C" BlobTOOLDLL_API bool RunSort(InsBlobConnection *blob, BlobConnectionResults& result, ccInsImage imageinput, Features_Blob sortfeature,int sortflag) {
	//【1】设置输入图像
	cv::Mat ImageInput = cv::Mat(imageinput.height, imageinput.width, CV_8UC1, imageinput.data, imageinput.stride);
	blob->ImageInputWidth = imageinput.width;
	blob->ImageInputHeight = imageinput.height;
	//
	//【2】运行函数
	if (blob->flagMask == 0) {
		blob->run_nomask(ImageInput);
	}
	else {
		blob->run_mask(ImageInput);
	}
	//
	blob->SortShape(sortfeature,sortflag);

	//【3】整理处理结果
	int contoursize = blob->connectionsMinAreaConfine.size();
	result.blobresult_unfiltered_nums = blob->connectionsMinAreaConfine.size();
	result.blobresult_unfiltered = new BlobConnectionResult[result.blobresult_unfiltered_nums];
	result.blobresult_filtered_nums = blob->ContoursSelectindex.size();
	result.blobresult_filtered = new BlobConnectionResult[result.blobresult_filtered_nums];
	//
	for (int i = 0; i < result.blobresult_unfiltered_nums; ++i) {
		//【3-1】
		//[0]
		BlobConnectionResult blobresult;
		//[1]
		blobresult.connectregion.rowstart = 0;
		blobresult.connectregion.rownums = 0;
		blobresult.connectregion.col_informations_forrow = nullptr;
		blobresult.connectregion.col_informations = nullptr;
		blobresult.connectregion.rowstart = blob->connectionsMinAreaConfine[i].rowstart;
		blobresult.connectregion.rownums = blob->connectionsMinAreaConfine[i].rowend - blob->connectionsMinAreaConfine[i].rowstart + 1;
		blobresult.connectregion.col_informations_forrow = new int[blobresult.connectregion.rownums];
		int countlength = 0;
		for (int j = 0; j < blob->connectionsMinAreaConfine[i].col_informations.size(); j++) {
			blobresult.connectregion.col_informations_forrow[j] = blob->connectionsMinAreaConfine[i].col_informations[j].size();
			countlength += blob->connectionsMinAreaConfine[i].col_informations[j].size();
		}
		blobresult.connectregion.col_informations = new int[countlength];
		countlength = 0;
		for (int j = 0; j < blob->connectionsMinAreaConfine[i].col_informations.size(); j++) {
			for (int k = 0; k < blob->connectionsMinAreaConfine[i].col_informations[j].size(); k++) {
				blobresult.connectregion.col_informations[countlength] = blob->connectionsMinAreaConfine[i].col_informations[j][k];
				countlength++;
			}
		}
		//[2]
		blobresult.contours = blob->contoursMinAreaConfine[i];
		//[3]
		blobresult.ID = i;
		//[4-0]
		if (blob->Areas.size() == contoursize) {
			blobresult.Area = blob->Areas[i];
		}
		else {
			blobresult.Area = 0;
		}
		//[4-1]
		if (blob->Perimeters.size() == contoursize) {
			blobresult.Perimeter = blob->Perimeters[i];
		}
		else {
			blobresult.Perimeter = 0;
		}
		//[4-2]
		if (blob->NumHoles.size() == contoursize) {
			blobresult.NumHoles = blob->NumHoles[i];
		}
		else {
			blobresult.NumHoles = 0;
		}
		//[4-3]
		if (blob->CenterMassXs.size() == contoursize) {
			blobresult.CenterMassX = blob->CenterMassXs[i];
			blobresult.CenterMassY = blob->CenterMassYs[i];
		}
		else {
			blobresult.CenterMassX = 0;
			blobresult.CenterMassY = 0;
		}
		//[4-4]
		if (blob->InertiaMaxs.size() == contoursize) {
			blobresult.InertiaMax = blob->InertiaMaxs[i];
			blobresult.InertiaMin = blob->InertiaMins[i];
			blobresult.InertiaX = blob->InertiaXs[i];
			blobresult.InertiaY = blob->InertiaYs[i];
			blobresult.Elongation = blob->Elongations[i];
		}
		else {
			blobresult.InertiaMax = 0;
			blobresult.InertiaMin = 0;
			blobresult.InertiaX = 0;
			blobresult.InertiaY = 0;
			blobresult.Elongation = 0;
		}
		//[4-6]
		if (blob->ACircularitys.size() == contoursize) {
			blobresult.ACircularity = blob->ACircularitys[i];
		}
		else {
			blobresult.ACircularity = 0;
		}
		//[4-7]
		if (blob->ACircularityRMSs.size() == contoursize) {
			blobresult.ACircularityRMS = blob->ACircularityRMSs[i];
		}
		else {
			blobresult.ACircularityRMS = 0;
		}
		//[4-8]
		if (blob->ImageBoundingBoxes.size() == contoursize) {
			blobresult.ImageBoundingBox.X = blob->ImageBoundingBoxes[i].x;
			blobresult.ImageBoundingBox.Y = blob->ImageBoundingBoxes[i].y;
			blobresult.ImageBoundingBox.Width = blob->ImageBoundingBoxes[i].width;
			blobresult.ImageBoundingBox.Height = blob->ImageBoundingBoxes[i].height;
			//
			blobresult.ImageBoundCenterX = blob->ImageBoundCenterXs[i];
			blobresult.ImageBoundCenterY = blob->ImageBoundCenterYs[i];
			blobresult.ImageBoundMinX = blob->ImageBoundMinXs[i];
			blobresult.ImageBoundMaxX = blob->ImageBoundMaxXs[i];
			blobresult.ImageBoundMinY = blob->ImageBoundMinYs[i];
			blobresult.ImageBoundMaxY = blob->ImageBoundMaxYs[i];
			blobresult.ImageBoundWidth = blob->ImageBoundWidths[i];
			blobresult.ImageBoundHeight = blob->ImageBoundHeights[i];
			blobresult.ImageBoundAspect = blob->ImageBoundAspects[i];
		}
		else {
			blobresult.ImageBoundingBox.X = 0;
			blobresult.ImageBoundingBox.Y = 0;
			blobresult.ImageBoundingBox.Width = 0;
			blobresult.ImageBoundingBox.Height = 0;
			//
			blobresult.ImageBoundCenterX = 0;
			blobresult.ImageBoundCenterY = 0;
			blobresult.ImageBoundMinX = 0;
			blobresult.ImageBoundMaxX = 0;
			blobresult.ImageBoundMinY = 0;
			blobresult.ImageBoundMaxY = 0;
			blobresult.ImageBoundWidth = 0;
			blobresult.ImageBoundHeight = 0;
			blobresult.ImageBoundAspect = 0;
		}
		//[4-5]
		if (blob->BoundingBoxes.size() == contoursize) {
			blobresult.BoundingBox.CenterX = blob->BoundingBoxes[i].center.x;
			blobresult.BoundingBox.CenterY = blob->BoundingBoxes[i].center.y;
			blobresult.BoundingBox.SideXLength = blob->BoundingBoxes[i].size.width;
			blobresult.BoundingBox.SideYLength = blob->BoundingBoxes[i].size.height;
			blobresult.BoundingBox.Rotation = (DEG2RAD(blob->BoundingBoxes[i].angle));
			//
			blobresult.BoundCenterX = blob->BoundAspects[i];
			blobresult.BoundCenterY = blob->BoundCenterYs[i];
			blobresult.BoundWidth = blob->BoundWidths[i];
			blobresult.BoundHeight = blob->BoundHeights[i];
			blobresult.BoundAspect = blob->BoundAspects[i];
		}
		else {
			blobresult.BoundingBox.CenterX = 0;
			blobresult.BoundingBox.CenterY = 0;
			blobresult.BoundingBox.SideXLength = 0;
			blobresult.BoundingBox.SideYLength = 0;
			blobresult.BoundingBox.Rotation = 0;
			//
			blobresult.BoundCenterX = 0;
			blobresult.BoundCenterY = 0;
			blobresult.BoundWidth = 0;
			blobresult.BoundHeight = 0;
			blobresult.BoundAspect = 0;
		}
		//[4-5]
		if (blob->MinAreaBoundingBoxes.size() == contoursize) {
			blobresult.MinAreaBoundingBox.CenterX = blob->MinAreaBoundingBoxes[i].center.x;
			blobresult.MinAreaBoundingBox.CenterY = blob->MinAreaBoundingBoxes[i].center.y;
			blobresult.MinAreaBoundingBox.SideXLength = blob->MinAreaBoundingBoxes[i].size.width;
			blobresult.MinAreaBoundingBox.SideYLength = blob->MinAreaBoundingBoxes[i].size.height;
			blobresult.MinAreaBoundingBox.Rotation = (DEG2RAD(blob->MinAreaBoundingBoxes[i].angle));
			//
			blobresult.MinAreaBoundCenterX = blob->MinAreaBoundAspects[i];
			blobresult.MinAreaBoundCenterY = blob->MinAreaBoundCenterYs[i];
			blobresult.MinAreaBoundWidth = blob->MinAreaBoundWidths[i];
			blobresult.MinAreaBoundHeight = blob->MinAreaBoundHeights[i];
			blobresult.MinAreaBoundAspect = blob->MinAreaBoundAspects[i];
		}
		else {
			blobresult.MinAreaBoundingBox.CenterX = 0;
			blobresult.MinAreaBoundingBox.CenterY = 0;
			blobresult.MinAreaBoundingBox.SideXLength = 0;
			blobresult.MinAreaBoundingBox.SideYLength = 0;
			blobresult.MinAreaBoundingBox.Rotation = 0;
			//
			blobresult.MinAreaBoundCenterX = 0;
			blobresult.MinAreaBoundCenterY = 0;
			blobresult.MinAreaBoundWidth = 0;
			blobresult.MinAreaBoundHeight = 0;
			blobresult.MinAreaBoundAspect = 0;
		}
		//[4-9]
		if (blob->PrincipalBoundingBoxes.size() == contoursize) {
			blobresult.PrincipalBoundingBox.CenterX = blob->PrincipalBoundingBoxes[i].center.x;
			blobresult.PrincipalBoundingBox.CenterY = blob->PrincipalBoundingBoxes[i].center.y;
			blobresult.PrincipalBoundingBox.SideXLength = blob->PrincipalBoundingBoxes[i].size.width;
			blobresult.PrincipalBoundingBox.SideYLength = blob->PrincipalBoundingBoxes[i].size.height;
			blobresult.PrincipalBoundingBox.Rotation = (DEG2RAD(blob->PrincipalBoundingBoxes[i].angle));
			//
			blobresult.PrincipalBoundCenterX = blob->PrincipalBoundAspects[i];
			blobresult.PrincipalBoundCenterY = blob->PrincipalBoundCenterYs[i];
			blobresult.PrincipalBoundWidth = blob->PrincipalBoundWidths[i];
			blobresult.PrincipalBoundHeight = blob->PrincipalBoundHeights[i];
			blobresult.PrincipalBoundAspect = blob->PrincipalBoundAspects[i];
		}
		else {
			blobresult.PrincipalBoundingBox.CenterX = 0;
			blobresult.PrincipalBoundingBox.CenterY = 0;
			blobresult.PrincipalBoundingBox.SideXLength = 0;
			blobresult.PrincipalBoundingBox.SideYLength = 0;
			blobresult.PrincipalBoundingBox.Rotation = 0;
			//
			blobresult.PrincipalBoundCenterX = 0;
			blobresult.PrincipalBoundCenterY = 0;
			blobresult.PrincipalBoundWidth = 0;
			blobresult.PrincipalBoundHeight = 0;
			blobresult.PrincipalBoundAspect = 0;
		}

		//[5]
		blobresult.FilteredOut = !(blob->IfSelectedContours[i]);

		//【3-2】
		result.blobresult_unfiltered[i] = blobresult;

		//【3-3】
		if (blob->IfSelectedContours[i]) {
			//获取i在SortContourIndexs中的索引
			int index = std::find(blob->SortContourIndexs.begin(), blob->SortContourIndexs.end(), i) - blob->SortContourIndexs.begin();
			result.blobresult_filtered[index] = blobresult;
		}
	}

	return true;
}





//二值图
extern "C" BlobTOOLDLL_API bool GetSegmentedImage(InsBlobConnection *blob, cv::Mat* outMat) {
	if (blob->ImageThresh.channels() != 1 || blob->ImageThresh.cols == 0 || blob->ImageThresh.rows == 0) {
		return false;
	}
	auto& mat = *outMat;
	blob->ImageThresh.copyTo(mat);
	return true;
}






extern "C" BlobTOOLDLL_API bool GetBlobImage(InsBlobConnection *blob, cv::Mat* outMat) {
	if (blob->ImageThresh.channels() != 1 || blob->ImageThresh.cols == 0 || blob->ImageThresh.rows == 0) {
		return false;
	}

	////【实现1】
	//int offsetx = blob->offsetMaskCut_x;
	//int offsety = blob->offsetMaskCut_y;
	////背景绘制为0
	//auto& matBlob = *outMat;
	//matBlob = Mat(blob->ImageThresh.size(), blob->ImageThresh.type(), Scalar(128));
	////前景绘制为255
	//for (int i = 0; i < blob->connections.size(); i++) {
	//	for (int j = 0; j < blob->connections[i].col_informations.size(); j++) {
	//		for (int k = 0; k < blob->connections[i].col_informations[j].size(); k += 2) {
	//			for (int p = blob->connections[i].col_informations[j][k]; p <= blob->connections[i].col_informations[j][k + 1]; p++) {
	//				matBlob.at <uchar>(blob->connections[i].rowstart + j - offsety, p - offsetx) = 255;
	//			}
	//		}
	//	}
	//}
	////孔绘制为0
	//vector<Region> connectionholes;
	//blob->getholes(blob->connections, connectionholes);
	//for (int i = 0; i < connectionholes.size(); i++) {
	//	for (int j = 0; j < connectionholes[i].col_informations.size(); j++) {
	//		for (int k = 0; k < connectionholes[i].col_informations[j].size(); k += 2) {
	//			for (int p = connectionholes[i].col_informations[j][k]; p <= connectionholes[i].col_informations[j][k + 1]; p++) {
	//				matBlob.at <uchar>(connectionholes[i].rowstart + j - offsety, p - offsetx) = 0;
	//			}
	//		}
	//	}
	//}


	////【实现2】20241024在用版本
	//auto& mat = *outMat;
	//blob->ImageThresh.copyTo(mat);
	//return true;
	//if (blob->IfCountContours == 0) {
	//	return false;
	//}
	////
	//auto& matBlob = *outMat;
	//matBlob = cv::Mat(blob->ImageThresh.size(), blob->ImageThresh.type(), cv::Scalar(128));
	////
	//vector<vector<cv::Point>> contoursoutside;
	//for (int i = 0; i < blob->contoursMinAreaConfine.size(); i++) {
	//	vector<cv::Point> contourtemp;
	//	int lengthtemp = blob->contoursMinAreaConfine[i].contouroutside.contourlength;
	//	for (int j = 0; j < lengthtemp;j++) {
	//		contourtemp.emplace_back(blob->contoursMinAreaConfine[i].contouroutside.contour[j].X, blob->contoursMinAreaConfine[i].contouroutside.contour[j].Y);
	//	}
	//	//
	//	contoursoutside.push_back(contourtemp);
	//}
	//if (contoursoutside.size()>0) {
	//	drawContours(matBlob, contoursoutside, -1, 0, cv::FILLED, 8, cv::noArray(), 2147483647, cv::Point(-blob->offsetMaskCut_x, -blob->offsetMaskCut_y));
	//}
	//
	//dilate(matBlob, matBlob, blob->elementSquare);
	//matBlob += blob->ImageThresh;



	////【实现3】绘制筛选后的region结果
	auto& matBlob = *outMat;
	matBlob = cv::Mat(blob->ImageThresh.size(), blob->ImageThresh.type(), cv::Scalar(0));
	for (int i = 0; i < blob->IfSelectedContours.size(); ++i) {
		if (blob->IfSelectedContours[i]) {
		     //绘制当前连通域
			auto connection = blob->connectionsMinAreaConfine[i];
			for (int j = 0; j < connection.col_informations.size(); j++) {
				for (int k = 0; k < connection.col_informations[j].size(); k += 2) {
					for (int p = connection.col_informations[j][k]; p <= connection.col_informations[j][k + 1]; p++) {
						matBlob.at <uchar>(connection.rowstart + j- blob->offsetMaskCut_y, p - blob->offsetMaskCut_x) = 255;
					}
				}
			}
		}
	}


	return true;
}




extern "C" BlobTOOLDLL_API bool GetFeatureValues_double(InsBlobConnection *blob, Features_Blob featurename,double* featurevalues,int& num) {
	if (blob->connectionsMinAreaConfine.size()==0) {
		num = 0;
		return false;
	}
	//
	num = blob->connectionsMinAreaConfine.size();
	featurevalues = new double[num];
	//
	//【1】
	if (featurename == Features_Blob::Area) {
		if (blob->Areas.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountArea();
		}
		for (int i = 0; i < num;i++) {
			featurevalues[i] = blob->Areas[i];
		}
		return true;
	}
	//【2】
	if (featurename == Features_Blob::Perimeter) {
		if (blob->Perimeters.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPerimeter();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->Perimeters[i];
		}
		return true;
	}
	//【3】
	if (featurename == Features_Blob::NumHoles) {
		if (blob->NumHoles.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountNumHoles();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->NumHoles[i];
		}
		return true;
	}


	//【4】
	if (featurename == Features_Blob::CenterMassX ) {
		if (blob->CenterMassXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCenter();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->CenterMassXs[i];
		}
		return true;
	}
	//【5】
	if (featurename == Features_Blob::CenterMassY) {
		if (blob->CenterMassYs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCenter();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->CenterMassYs[i];
		}
		return true;
	}
	//【6】
	if (featurename == Features_Blob::InertiaX) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->InertiaXs[i];
		}
		return true;
	}
	//【7】
	if (featurename == Features_Blob::InertiaY) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->InertiaYs[i];
		}
		return true;
	}	
	//【8】
	if (featurename == Features_Blob::InertiaMin) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->InertiaMins[i];
		}
		return true;
	}	
	//【9】
	if (featurename == Features_Blob::InertiaMax) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->InertiaMaxs[i];
		}
		return true;
	}	
	//【10】
	if (featurename == Features_Blob::Elongation) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->Elongations[i];
		}
		return true;
	}
	//【11】
	if (featurename == Features_Blob::ACircularity) {
		if (blob->ACircularitys.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCircularity();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ACircularitys[i];
		}
		return true;
	}
	//【12】
	if (featurename == Features_Blob::ACircularityRMS) {
		if (blob->ACircularityRMSs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCircularityRMS();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ACircularityRMSs[i];
		}
		return true;
	}
	//【13】
	if (featurename == Features_Blob::ImageBoundCenterX) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundCenterXs[i];
		}
		return true;
	}
	//【14】
	if (featurename == Features_Blob::ImageBoundCenterY) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundCenterYs[i];
		}
		return true;
	}
	//【15】
	if (featurename == Features_Blob::ImageBoundMinX) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundMinXs[i];
		}
		return true;
	}
	//【16】
	if (featurename == Features_Blob::ImageBoundMaxX ) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundMaxXs[i];
		}
		return true;
	}
	//【17】
	if (featurename == Features_Blob::ImageBoundMinY) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundMinYs[i];
		}
		return true;
	}
	//【18】
	if (featurename == Features_Blob::ImageBoundMaxY) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundMaxYs[i];
		}
		return true;
	}
	//【19】
	if (featurename == Features_Blob::ImageBoundWidth) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundWidths[i];
		}
		return true;
	}
	//【20】
	if (featurename == Features_Blob::ImageBoundHeight) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundHeights[i];
		}
		return true;
	}
	//【21】
	if (featurename == Features_Blob::ImageBoundAspect) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->ImageBoundAspects[i];
		}
		return true;
	}
	//【22】
	if (featurename == Features_Blob::Angle) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->Angles[i];
		}
		return true;
	}
	//【23】
	if (featurename == Features_Blob::PrincipalBoundCenterX) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->PrincipalBoundCenterXs[i];
		}
		return true;
	}
	//【24】
	if (featurename == Features_Blob::PrincipalBoundCenterY) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->PrincipalBoundCenterYs[i];
		}
		return true;
	}
	//【25】
	if (featurename == Features_Blob::PrincipalBoundWidth) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->PrincipalBoundWidths[i];
		}
		return true;
	}
	//【26】
	if (featurename == Features_Blob::PrincipalBoundHeight) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->PrincipalBoundHeights[i];
		}
		return true;
	}
	//【27】
	if (featurename == Features_Blob::PrincipalBoundAspect) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->PrincipalBoundAspects[i];
		}
		return true;
	}

	//【28】
	if (featurename == Features_Blob::MinAreaBoundCenterX) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->MinAreaBoundCenterXs[i];
		}
		return true;
	}
	//【6】
	if (featurename == Features_Blob::MinAreaBoundCenterY) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->MinAreaBoundCenterYs[i];
		}
		return true;
	}
	//【6】
	if (featurename == Features_Blob::MinAreaBoundWidth) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->MinAreaBoundWidths[i];
		}
		return true;
	}
	//【6】
	if (featurename == Features_Blob::MinAreaBoundHeight) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->MinAreaBoundHeights[i];
		}
		return true;
	}
	//【6】
	if (featurename == Features_Blob::MinAreaBoundAspect) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->MinAreaBoundAspects[i];
		}
		return true;
	}
	//【11】
	if (featurename == Features_Blob::BoundCenterX) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->BoundCenterXs[i];
		}
		return true;
	}
	if (featurename == Features_Blob::BoundCenterY) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->BoundCenterYs[i];
		}
		return true;
	}
	if (featurename == Features_Blob::BoundWidth) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->BoundWidths[i];
		}
		return true;
	}
	if (featurename == Features_Blob::BoundHeight) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->BoundHeights[i];
		}
		return true;
	}
	if (featurename == Features_Blob::BoundAspect) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			featurevalues[i] = blob->BoundAspects[i];
		}
		return true;
	}
	return true;
}





extern "C" BlobTOOLDLL_API bool GetFeatureValues_rect(InsBlobConnection *blob,ccInsRectangle* imageboundingbox,int& num) {
	if (blob->connectionsMinAreaConfine.size() == 0) {
		num = 0;
		return false;
	}
	//
	num = blob->connectionsMinAreaConfine.size();
	imageboundingbox = new ccInsRectangle[num];
	//
	//【1】
	if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
		blob->CountImageBoundingbox();
	}
	for (int i = 0; i < num; i++) {
		imageboundingbox[i].X = blob->ImageBoundingBoxes[i].x;
		imageboundingbox[i].Y = blob->ImageBoundingBoxes[i].y;
		imageboundingbox[i].Width= blob->ImageBoundingBoxes[i].width;
		imageboundingbox[i].Height = blob->ImageBoundingBoxes[i].height;
	}
	return true;
}





extern "C" BlobTOOLDLL_API bool GetFeatureValues_rotatedboundingbox(InsBlobConnection *blob, BoundingboxStyle_Blob boundingboxstyle, ccInsRotatedRect* boundingbox, int& num) {
	if (blob->connectionsMinAreaConfine.size() == 0) {
		num = 0;
		return false;
	}
	//
	num = blob->connectionsMinAreaConfine.size();
	boundingbox = new ccInsRotatedRect[num];
	//
	if (boundingboxstyle == BoundingboxStyle_Blob::MinArea) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			boundingbox[i].CenterX = blob->MinAreaBoundingBoxes[i].center.x;
			boundingbox[i].CenterY = blob->MinAreaBoundingBoxes[i].center.y;
			boundingbox[i].SideXLength = blob->MinAreaBoundingBoxes[i].size.width;
			boundingbox[i].SideYLength = blob->MinAreaBoundingBoxes[i].size.height;
			boundingbox[i].Rotation = blob->MinAreaBoundingBoxes[i].angle;
		}
		return true;
	}
	if (boundingboxstyle == BoundingboxStyle_Blob::Principal) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		for (int i = 0; i < num; i++) {
			boundingbox[i].CenterX = blob->PrincipalBoundingBoxes[i].center.x;
			boundingbox[i].CenterY = blob->PrincipalBoundingBoxes[i].center.y;
			boundingbox[i].SideXLength = blob->PrincipalBoundingBoxes[i].size.width;
			boundingbox[i].SideYLength = blob->PrincipalBoundingBoxes[i].size.height;
			boundingbox[i].Rotation = blob->PrincipalBoundingBoxes[i].angle;
		}
		return true;
	}


	return true;
}


extern "C" BlobTOOLDLL_API bool GetFeatureValues_angleboundingbox(InsBlobConnection *blob, double angleboundingbox, ccInsRotatedRect* boundingbox, int& num) {
	if (blob->connectionsMinAreaConfine.size() == 0) {
		num = 0;
		return false;
	}
	//
	num = blob->connectionsMinAreaConfine.size();
	boundingbox = new ccInsRotatedRect[num];
	//
	if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size() || abs(blob->angleBoundingbox - angleboundingbox) < Accurateness) {
		blob->angleBoundingbox = angleboundingbox;
		blob->CountBoundingbox();
	}
	for (int i = 0; i < num; i++) {
		boundingbox[i].CenterX = blob->BoundingBoxes[i].center.x;
		boundingbox[i].CenterY = blob->BoundingBoxes[i].center.y;
		boundingbox[i].SideXLength = blob->BoundingBoxes[i].size.width;
		boundingbox[i].SideYLength = blob->BoundingBoxes[i].size.height;
		boundingbox[i].Rotation = blob->BoundingBoxes[i].angle;
	}
	return true;
}








extern "C" BlobTOOLDLL_API bool GetFeatureValue_double(InsBlobConnection *blob, Features_Blob featurename,int index, double& featurevalues) {
	int num = blob->connectionsMinAreaConfine.size();
	//
	if (blob->connectionsMinAreaConfine.size() == 0 || index>=num) {
		featurevalues = 0;
		return false;
	}
	//
	featurevalues = 0;
	//【1】
	if (featurename == Features_Blob::Area) {
		if (blob->Areas.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountArea();
		}
		featurevalues = blob->Areas[index];
		return true;
	}
	//【2】
	if (featurename == Features_Blob::Perimeter) {
		if (blob->Perimeters.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPerimeter();
		}
		featurevalues = blob->Perimeters[index];
		return true;
	}
	//【3】
	if (featurename == Features_Blob::NumHoles) {
		if (blob->NumHoles.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountNumHoles();
		}
		featurevalues = blob->NumHoles[index];
		return true;
	}


	//【4】
	if (featurename == Features_Blob::CenterMassX) {
		if (blob->CenterMassXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCenter();
		}
		featurevalues = blob->CenterMassXs[index];
		return true;
	}
	//【5】
	if (featurename == Features_Blob::CenterMassY) {
		if (blob->CenterMassYs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCenter();
		}
		featurevalues = blob->CenterMassYs[index];
		return true;
	}
	//【6】
	if (featurename == Features_Blob::InertiaX) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		featurevalues = blob->InertiaXs[index];
		return true;
	}
	//【7】
	if (featurename == Features_Blob::InertiaY) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		featurevalues = blob->InertiaYs[index];
		return true;
	}
	//【8】
	if (featurename == Features_Blob::InertiaMin) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		featurevalues = blob->InertiaMins[index];
		return true;
	}
	//【9】
	if (featurename == Features_Blob::InertiaMax) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		featurevalues = blob->InertiaMaxs[index];
		return true;
	}
	//【10】
	if (featurename == Features_Blob::Elongation) {
		if (blob->InertiaXs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountInertiaFeatures();
		}
		featurevalues = blob->Elongations[index];
		return true;
	}
	//【11】
	if (featurename == Features_Blob::ACircularity) {
		if (blob->ACircularitys.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCircularity();
		}
		featurevalues = blob->ACircularitys[index];
		return true;
	}
	//【12】
	if (featurename == Features_Blob::ACircularityRMS) {
		if (blob->ACircularityRMSs.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountCircularityRMS();
		}
		featurevalues = blob->ACircularityRMSs[index];
		return true;
	}
	//【13】
	if (featurename == Features_Blob::ImageBoundCenterX) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundCenterXs[index];
		return true;
	}
	//【14】
	if (featurename == Features_Blob::ImageBoundCenterY) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundCenterYs[index];
		return true;
	}
	//【15】
	if (featurename == Features_Blob::ImageBoundMinX) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundMinXs[index];
		return true;
	}
	//【16】
	if (featurename == Features_Blob::ImageBoundMaxX) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundMaxXs[index];
		return true;
	}
	//【17】
	if (featurename == Features_Blob::ImageBoundMinY) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundMinYs[index];
		return true;
	}
	//【18】
	if (featurename == Features_Blob::ImageBoundMaxY) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundMaxYs[index];
		return true;
	}
	//【19】
	if (featurename == Features_Blob::ImageBoundWidth) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundWidths[index];
		return true;
	}
	//【20】
	if (featurename == Features_Blob::ImageBoundHeight) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundHeights[index];
		return true;
	}
	//【21】
	if (featurename == Features_Blob::ImageBoundAspect) {
		if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountImageBoundingbox();
		}
		featurevalues = blob->ImageBoundAspects[index];
		return true;
	}
	//【22】
	if (featurename == Features_Blob::Angle) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		featurevalues = blob->Angles[index];
		return true;
	}
	//【23】
	if (featurename == Features_Blob::PrincipalBoundCenterX) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		featurevalues = blob->PrincipalBoundCenterXs[index];
		return true;
	}
	//【24】
	if (featurename == Features_Blob::PrincipalBoundCenterY) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		featurevalues = blob->PrincipalBoundCenterYs[index];
		return true;
	}
	//【25】
	if (featurename == Features_Blob::PrincipalBoundWidth) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		featurevalues = blob->PrincipalBoundWidths[index];
		return true;
	}
	//【26】
	if (featurename == Features_Blob::PrincipalBoundHeight) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		featurevalues = blob->PrincipalBoundHeights[index];
		return true;
	}
	//【27】
	if (featurename == Features_Blob::PrincipalBoundAspect) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		featurevalues = blob->PrincipalBoundAspects[index];
		return true;
	}

	//【28】
	if (featurename == Features_Blob::MinAreaBoundCenterX) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		featurevalues = blob->MinAreaBoundCenterXs[index];
		return true;
	}
	//【29】
	if (featurename == Features_Blob::MinAreaBoundCenterY) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		featurevalues = blob->MinAreaBoundCenterYs[index];
		return true;
	}
	//【30】
	if (featurename == Features_Blob::MinAreaBoundWidth) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		featurevalues = blob->MinAreaBoundWidths[index];
		return true;
	}
	//【31】
	if (featurename == Features_Blob::MinAreaBoundHeight) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		featurevalues = blob->MinAreaBoundHeights[index];
		return true;
	}
	//【32】
	if (featurename == Features_Blob::MinAreaBoundAspect) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		featurevalues = blob->MinAreaBoundAspects[index];
		return true;
	}
	//【33】
	if (featurename == Features_Blob::BoundCenterX) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		featurevalues = blob->BoundCenterXs[index];
		return true;
	}
	//【34】
	if (featurename == Features_Blob::BoundCenterY) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		featurevalues = blob->BoundCenterYs[index];
		return true;
	}
	//【35】
	if (featurename == Features_Blob::BoundWidth) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		featurevalues = blob->BoundWidths[index];
		return true;
	}
	//【36】
	if (featurename == Features_Blob::BoundHeight) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		featurevalues = blob->BoundHeights[index];
		return true;
	}
	//【37】
	if (featurename == Features_Blob::BoundAspect) {
		if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountBoundingbox();
		}
		featurevalues = blob->BoundAspects[index];
		return true;
	}
	return true;
}

extern "C" BlobTOOLDLL_API bool GetFeatureValue_rect(InsBlobConnection *blob, int index, ccInsRectangle& imageboundingbox) {
	int num = blob->connectionsMinAreaConfine.size();
	//
	if (blob->connectionsMinAreaConfine.size() == 0 || index >= num) {
		imageboundingbox.X = 0;
		imageboundingbox.Y = 0;
		imageboundingbox.Width = 0;
		imageboundingbox.Height = 0;
		return false;
	}
	//
	imageboundingbox.X = 0;
	imageboundingbox.Y = 0;
	imageboundingbox.Width = 0;
	imageboundingbox.Height = 0;
	//【1】
	if (blob->ImageBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
		blob->CountImageBoundingbox();
	}
	imageboundingbox.X = blob->ImageBoundingBoxes[index].x;
	imageboundingbox.Y = blob->ImageBoundingBoxes[index].y;
	imageboundingbox.Width = blob->ImageBoundingBoxes[index].width;
	imageboundingbox.Height = blob->ImageBoundingBoxes[index].height;
	return true;
}

extern "C" BlobTOOLDLL_API bool GetFeatureValue_rotatedboundingbox(InsBlobConnection *blob, BoundingboxStyle_Blob boundingboxstyle, int index, ccInsRotatedRect& boundingbox) {
	int num = blob->connectionsMinAreaConfine.size();
	//
	if (blob->connectionsMinAreaConfine.size() == 0 || index >= num) {
		boundingbox.CenterX = 0;
		boundingbox.CenterY = 0;
		boundingbox.SideXLength = 0;
		boundingbox.SideYLength = 0;
		boundingbox.Rotation = 0;
		return false;
	}
	//
	boundingbox.CenterX = 0;
	boundingbox.CenterY = 0;
	boundingbox.SideXLength = 0;
	boundingbox.SideYLength = 0;
	boundingbox.Rotation = 0;
	//
	if (boundingboxstyle == BoundingboxStyle_Blob::MinArea) {
		if (blob->MinAreaBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountMinAreaBoundingbox();
		}
		boundingbox.CenterX = blob->MinAreaBoundingBoxes[index].center.x;
		boundingbox.CenterY = blob->MinAreaBoundingBoxes[index].center.y;
		boundingbox.SideXLength = blob->MinAreaBoundingBoxes[index].size.width;
		boundingbox.SideYLength = blob->MinAreaBoundingBoxes[index].size.height;
		boundingbox.Rotation = blob->MinAreaBoundingBoxes[index].angle;
		return true;
	}
	if (boundingboxstyle == BoundingboxStyle_Blob::Principal) {
		if (blob->PrincipalBoundingBoxes.size() != blob->connectionsMinAreaConfine.size()) {
			blob->CountPrincipalBoundingbox();
		}
		boundingbox.CenterX = blob->PrincipalBoundingBoxes[index].center.x;
		boundingbox.CenterY = blob->PrincipalBoundingBoxes[index].center.y;
		boundingbox.SideXLength = blob->PrincipalBoundingBoxes[index].size.width;
		boundingbox.SideYLength = blob->PrincipalBoundingBoxes[index].size.height;
		boundingbox.Rotation = blob->PrincipalBoundingBoxes[index].angle;
		return true;
	}


	return true;
}

extern "C" BlobTOOLDLL_API bool GetFeatureValue_angleboundingbox(InsBlobConnection *blob, double angleboundingbox, int index, ccInsRotatedRect& boundingbox) {
	int num = blob->connectionsMinAreaConfine.size();
	//
	if (blob->connectionsMinAreaConfine.size() == 0 || index >= num) {
		boundingbox.CenterX = 0;
		boundingbox.CenterY = 0;
		boundingbox.SideXLength = 0;
		boundingbox.SideYLength = 0;
		boundingbox.Rotation = 0;
		return false;
	}
	//
	boundingbox.CenterX = 0;
	boundingbox.CenterY = 0;
	boundingbox.SideXLength = 0;
	boundingbox.SideYLength = 0;
	boundingbox.Rotation = 0;
	//
	if (blob->BoundingBoxes.size() != blob->connectionsMinAreaConfine.size() || abs(blob->angleBoundingbox-angleboundingbox)<Accurateness) {
		blob->angleBoundingbox = angleboundingbox;
		blob->CountBoundingbox();
	}
	boundingbox.CenterX = blob->BoundingBoxes[index].center.x;
	boundingbox.CenterY = blob->BoundingBoxes[index].center.y;
	boundingbox.SideXLength = blob->BoundingBoxes[index].size.width;
	boundingbox.SideYLength = blob->BoundingBoxes[index].size.height;
	boundingbox.Rotation = blob->BoundingBoxes[index].angle;
	return true;
}




///////////////////////////////////////////设置ROI


//绘制ROI--椭圆
extern "C" BlobTOOLDLL_API bool SetRegion_Ellipse(InsBlobConnection *blob, ccInsEllipse ellipse, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	//blob->DrawMaskRegion(x,y, radiusL, radiusS,angle,  flag);
	return blob->CreateMaskCut(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);

}


//绘制ROI--点集
extern "C" BlobTOOLDLL_API bool SetRegion_Polygon(InsBlobConnection *blob, ccInsPolygon polygon, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	InsPolygon Polygons;
	for (int i = 0; i < polygon.NumPoints; i++) {
		Polygons.points.push_back(cv::Point2f(polygon.Xs[i], polygon.Ys[i]));
	}
	return blob->CreateMaskCut(Polygons, inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
}





//绘制ROI--矩形
extern "C" BlobTOOLDLL_API bool SetRegion_Rectangle(InsBlobConnection *blob, ccInsRectangle rectangle, int flag, int inputimagewidth, int inputimageheight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	return blob->CreateMaskCut(InsRectangle(rectangle.X, rectangle.Y, rectangle.Width, rectangle.Height), inputimagewidth, inputimageheight, flag, 1, maskx, masky, maskwidth, maskheight);
}




//不启用ROI
extern "C" BlobTOOLDLL_API bool SetRegion_Void(InsBlobConnection *blob, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	return blob->CreateMaskCut(maskx, masky, maskwidth, maskheight);
}




//设置Mask
extern "C" BlobTOOLDLL_API bool SetMaskImage(InsBlobConnection *blob, ccInsImage MaskImage, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	if (blob->InputDepth==0) {
		//8grey
		blob->SetMaskImage(MaskImage, InputImageWidth, InputImageHeight, maskx, masky, maskwidth, maskheight);
	}
	else if(blob->InputDepth == 1){
		//16grey
		blob->SetMaskImage_16range(MaskImage, InputImageWidth, InputImageHeight);

	}
	return true;
}


//设置Mask
extern "C" BlobTOOLDLL_API bool SetMaskImageCut(InsBlobConnection *blob, ccInsImage MaskImage, int offsetx, int offsety, int InputImageWidth, int InputImageHeight, double& maskx, double& masky, double&maskwidth, double& maskheight) {
	blob->SetMaskImage(MaskImage, InputImageWidth, InputImageHeight, offsetx, offsety, maskx, masky, maskwidth, maskheight);
	return true;
}









