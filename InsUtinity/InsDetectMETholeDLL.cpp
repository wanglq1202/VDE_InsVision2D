#include"pch.h"
#include"InsDetectMEThole.h"


#ifdef INSUTINITY_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define DLL_API  __declspec(dllimport)  // 同上
#endif



///////////////////////////////////////////////////////////////////////////////【1】
extern "C" DLL_API  void CreateDetectMETholeInstance(InsDetectMETHole *& tool) {
	tool = new InsDetectMETHole();
}


extern "C" DLL_API  void DestroyDetectMETholeInstance(InsDetectMETHole *tool) {
	if (tool != NULL)
		delete tool;
}








extern "C" DLL_API  bool Run_DetectMEThole_2(InsDetectMETHole *tool, ccInsImage inputimage,  int binarythreshlow, int binarythreshhigh, int areathresh,
	int disthrelow, int disthrehigh,double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
	int Ifcountfitcircle, int Ifcountoutercircle, int Ifcountinnercircle, int Ifcountminareaboundingboxes, int Ifcountboundingboxes,
	InsDetectMETHoleResult& result) {
	//【1】
	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	//【2】
	vector<cv::Point2d> RightCenters;
	vector<cv::Point2d> LossCenters;
	vector<cv::Point2d> WrongCenters;
	vector<cv::Point2d> StandardCenters;
	vector<int> Labelsofcontours;
	vector<InsLine> lines;
	//
	vector<vector<cv::Point>> contoursselect;
	vector<cv::Vec2i> RightCenters_labels;
	vector<cv::Vec2i> LossCenters_labels;
	vector<cv::Vec2i> StandardCenters_labels;
	//
	vector<int> RightCentersIndex;
	vector<int> WrongCentersIndex;
	//
	vector<InsCircle> fitcircles;
	vector<InsCircle> outercircles;
	vector<InsCircle> innercircles;
	//
	vector<InsRectangleAffine> minareaboundingboxes;
	vector<InsRectangle> boundingboxes;
	//
	int flag0 = tool->Run_union(imageinput, binarythreshlow,binarythreshhigh, areathresh, disthrelow, disthrehigh, 
		radiusreference,angleReference, bordershieldsize, resultacceptrange, unionsize,
		contoursselect, Labelsofcontours,
		RightCenters, RightCenters_labels, RightCentersIndex,
		LossCenters, LossCenters_labels,
		WrongCenters, WrongCentersIndex,
		StandardCenters, StandardCenters_labels,
		lines,
		Ifcountfitcircle, fitcircles,
		Ifcountoutercircle, outercircles,
		Ifcountinnercircle, innercircles,
		Ifcountminareaboundingboxes, minareaboundingboxes,
		Ifcountboundingboxes, boundingboxes
	);

	if (flag0 == 0) {
		return false;
	}



	//【3】
	//[1]
	result.RightCentersnum = RightCenters.size();
	//
	result.RightCenters = new ccInsPoint[result.RightCentersnum];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters[i].X = RightCenters[i].x;
		result.RightCenters[i].Y = RightCenters[i].y;
	}
	//
	//
	result.RightCenters_indexes = new int[result.RightCentersnum];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters_indexes[i] = RightCentersIndex[i];
	}
	//
	result.RightCenters_labels = new int[result.RightCentersnum * 2];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters_labels[i * 2] = RightCenters_labels[i][0];
		result.RightCenters_labels[i * 2 + 1] = RightCenters_labels[i][1];
	}
	//[2]
	result.LossCentersnum = LossCenters.size();
	//
	result.LossCenters = new ccInsPoint[result.LossCentersnum];
	for (int i = 0; i < result.LossCentersnum; i++) {
		result.LossCenters[i].X = LossCenters[i].x;
		result.LossCenters[i].Y = LossCenters[i].y;
	}
	//
	result.LossCenters_labels = new int[result.LossCentersnum * 2];
	for (int i = 0; i < result.LossCentersnum; i++) {
		result.LossCenters_labels[i * 2] = LossCenters_labels[i][0];
		result.LossCenters_labels[i * 2 + 1] = LossCenters_labels[i][1];
	}
	//[3]
	result.WrongCentersnum = WrongCenters.size();
	//
	result.WrongCenters = new ccInsPoint[result.WrongCentersnum];
	for (int i = 0; i < result.WrongCentersnum; i++) {
		result.WrongCenters[i].X = WrongCenters[i].x;
		result.WrongCenters[i].Y = WrongCenters[i].y;
	}
	//
	result.WrongCenters_indexes = new int[result.WrongCentersnum];
	for (int i = 0; i < result.WrongCentersnum; i++) {
		result.WrongCenters_indexes[i] = WrongCentersIndex[i];
	}
	//[4]
	result.StandardCentersnum = StandardCenters.size();
	//
	result.StandardCenters = new ccInsPoint[result.StandardCentersnum];
	for (int i = 0; i < result.StandardCentersnum; i++) {
		result.StandardCenters[i].X = StandardCenters[i].x;
		result.StandardCenters[i].Y = StandardCenters[i].y;
	}
	//
	result.StandardCenters_labels = new int[result.StandardCentersnum * 2];
	for (int i = 0; i < result.StandardCentersnum; i++) {
		result.StandardCenters_labels[i * 2] = StandardCenters_labels[i][0];
		result.StandardCenters_labels[i * 2 + 1] = StandardCenters_labels[i][1];
	}
	//[5]
	result.linesnum = lines.size();
	result.lines = new ccInsLine[result.linesnum];
	for (int i = 0; i < result.linesnum; i++) {
		result.lines[i].X = lines[i].start.x;
		result.lines[i].Y = lines[i].start.y;
		result.lines[i].Rotation = lines[i].angle;

	}
	//[6]
	result.fitcirclesnum = fitcircles.size();
	result.fitcircles = new ccInsCircle[result.fitcirclesnum];
	for (int i = 0; i < result.fitcirclesnum; i++) {
		result.fitcircles[i].CenterX = fitcircles[i].center.x;
		result.fitcircles[i].CenterY = fitcircles[i].center.y;
		result.fitcircles[i].Radius = fitcircles[i].radius;
	}
	//
	result.outercirclesnum = outercircles.size();
	result.outercircles = new ccInsCircle[result.outercirclesnum];
	for (int i = 0; i < result.outercirclesnum; i++) {
		result.outercircles[i].CenterX = outercircles[i].center.x;
		result.outercircles[i].CenterY = outercircles[i].center.y;
		result.outercircles[i].Radius = outercircles[i].radius;
	}
	//
	result.innercirclesnum = innercircles.size();
	result.innercircles = new ccInsCircle[result.innercirclesnum];
	for (int i = 0; i < result.innercirclesnum; i++) {
		result.innercircles[i].CenterX = innercircles[i].center.x;
		result.innercircles[i].CenterY = innercircles[i].center.y;
		result.innercircles[i].Radius = innercircles[i].radius;
	}
	//[7]
	result.minareaboundingboxesnum = minareaboundingboxes.size();
	result.minareaboundingboxes = new ccInsRotatedRect[result.minareaboundingboxesnum];
	for (int i = 0; i < result.minareaboundingboxesnum; i++) {
		result.minareaboundingboxes[i].CenterX = minareaboundingboxes[i].center.x;
		result.minareaboundingboxes[i].CenterY = minareaboundingboxes[i].center.y;
		result.minareaboundingboxes[i].SideXLength = minareaboundingboxes[i].size.width;
		result.minareaboundingboxes[i].SideYLength = minareaboundingboxes[i].size.height;
		result.minareaboundingboxes[i].Rotation = minareaboundingboxes[i].angle;
	}
	//
	result.boundingboxessnum = boundingboxes.size();
	result.boundingboxes = new ccInsRectangle[result.boundingboxessnum];
	for (int i = 0; i < result.boundingboxessnum; i++) {
		result.boundingboxes[i].X = boundingboxes[i].x;
		result.boundingboxes[i].Y = boundingboxes[i].y;
		result.boundingboxes[i].Width = boundingboxes[i].width;
		result.boundingboxes[i].Height = boundingboxes[i].height;
	}

	//[7]
	result.contoursnum = contoursselect.size();
	result.Labelsofcontours = new int[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.Labelsofcontours[i] = Labelsofcontours[i];
	}
	//[8]
	result.contours = new contour[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.contours[i].contourlength = contoursselect[i].size();
		result.contours[i].contour = new ccInsPoint[result.contours[i].contourlength];
		for (int j = 0; j < result.contours[i].contourlength; j++) {
			result.contours[i].contour[j].X = contoursselect[i][j].x;
			result.contours[i].contour[j].Y = contoursselect[i][j].y;
		}
	}



	return true;

}







extern "C" DLL_API  bool Run_DetectMEThole_2_anyangle(InsDetectMETHole *tool, ccInsImage inputimage, int binarythreshlow, int binarythreshhigh, int areathresh,
	int disthrelow, int disthrehigh, double radiusreference, double angleReference_1, double angleReference_2, int bordershieldsize, int resultacceptrange, int unionsize,
	int Ifcountfitcircle, int Ifcountoutercircle, int Ifcountinnercircle, int Ifcountminareaboundingboxes, int Ifcountboundingboxes,
	InsDetectMETHoleResult& result) {
	//【1】
	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	//【2】
	vector<cv::Point2d> RightCenters;
	vector<cv::Point2d> LossCenters;
	vector<cv::Point2d> WrongCenters;
	vector<cv::Point2d> StandardCenters;
	vector<int> Labelsofcontours;
	vector<InsLine> lines;
	//
	vector<vector<cv::Point>> contoursselect;
	vector<cv::Vec2i> RightCenters_labels;
	vector<cv::Vec2i> LossCenters_labels;
	vector<cv::Vec2i> StandardCenters_labels;
	//
	vector<int> RightCentersIndex;
	vector<int> WrongCentersIndex;
	//
	vector<InsCircle> fitcircles;
	vector<InsCircle> outercircles;
	vector<InsCircle> innercircles;
	//
	vector<InsRectangleAffine> minareaboundingboxes;
	vector<InsRectangle> boundingboxes;
	//
	int flag0 = tool->Run_union(imageinput, binarythreshlow, binarythreshhigh, areathresh, disthrelow, disthrehigh,
		radiusreference, angleReference_1,  angleReference_2, bordershieldsize, resultacceptrange, unionsize,
		contoursselect, Labelsofcontours,
		RightCenters, RightCenters_labels, RightCentersIndex,
		LossCenters, LossCenters_labels,
		WrongCenters, WrongCentersIndex,
		StandardCenters, StandardCenters_labels,
		lines,
		Ifcountfitcircle, fitcircles,
		Ifcountoutercircle, outercircles,
		Ifcountinnercircle, innercircles,
		Ifcountminareaboundingboxes, minareaboundingboxes,
		Ifcountboundingboxes, boundingboxes
	);

	if (flag0 == 0) {
		return false;
	}



	//【3】
	//[1]
	result.RightCentersnum = RightCenters.size();
	//
	result.RightCenters = new ccInsPoint[result.RightCentersnum];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters[i].X = RightCenters[i].x;
		result.RightCenters[i].Y = RightCenters[i].y;
	}
	//
	//
	result.RightCenters_indexes = new int[result.RightCentersnum];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters_indexes[i] = RightCentersIndex[i];
	}
	//
	result.RightCenters_labels = new int[result.RightCentersnum * 2];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters_labels[i * 2] = RightCenters_labels[i][0];
		result.RightCenters_labels[i * 2 + 1] = RightCenters_labels[i][1];
	}
	//[2]
	result.LossCentersnum = LossCenters.size();
	//
	result.LossCenters = new ccInsPoint[result.LossCentersnum];
	for (int i = 0; i < result.LossCentersnum; i++) {
		result.LossCenters[i].X = LossCenters[i].x;
		result.LossCenters[i].Y = LossCenters[i].y;
	}
	//
	result.LossCenters_labels = new int[result.LossCentersnum * 2];
	for (int i = 0; i < result.LossCentersnum; i++) {
		result.LossCenters_labels[i * 2] = LossCenters_labels[i][0];
		result.LossCenters_labels[i * 2 + 1] = LossCenters_labels[i][1];
	}
	//[3]
	result.WrongCentersnum = WrongCenters.size();
	//
	result.WrongCenters = new ccInsPoint[result.WrongCentersnum];
	for (int i = 0; i < result.WrongCentersnum; i++) {
		result.WrongCenters[i].X = WrongCenters[i].x;
		result.WrongCenters[i].Y = WrongCenters[i].y;
	}
	//
	result.WrongCenters_indexes = new int[result.WrongCentersnum];
	for (int i = 0; i < result.WrongCentersnum; i++) {
		result.WrongCenters_indexes[i] = WrongCentersIndex[i];
	}
	//[4]
	result.StandardCentersnum = StandardCenters.size();
	//
	result.StandardCenters = new ccInsPoint[result.StandardCentersnum];
	for (int i = 0; i < result.StandardCentersnum; i++) {
		result.StandardCenters[i].X = StandardCenters[i].x;
		result.StandardCenters[i].Y = StandardCenters[i].y;
	}
	//
	result.StandardCenters_labels = new int[result.StandardCentersnum * 2];
	for (int i = 0; i < result.StandardCentersnum; i++) {
		result.StandardCenters_labels[i * 2] = StandardCenters_labels[i][0];
		result.StandardCenters_labels[i * 2 + 1] = StandardCenters_labels[i][1];
	}
	//[5]
	result.linesnum = lines.size();
	result.lines = new ccInsLine[result.linesnum];
	for (int i = 0; i < result.linesnum; i++) {
		result.lines[i].X = lines[i].start.x;
		result.lines[i].Y = lines[i].start.y;
		result.lines[i].Rotation = lines[i].angle;

	}
	//[6]
	result.fitcirclesnum = fitcircles.size();
	result.fitcircles = new ccInsCircle[result.fitcirclesnum];
	for (int i = 0; i < result.fitcirclesnum; i++) {
		result.fitcircles[i].CenterX = fitcircles[i].center.x;
		result.fitcircles[i].CenterY = fitcircles[i].center.y;
		result.fitcircles[i].Radius = fitcircles[i].radius;
	}
	//
	result.outercirclesnum = outercircles.size();
	result.outercircles = new ccInsCircle[result.outercirclesnum];
	for (int i = 0; i < result.outercirclesnum; i++) {
		result.outercircles[i].CenterX = outercircles[i].center.x;
		result.outercircles[i].CenterY = outercircles[i].center.y;
		result.outercircles[i].Radius = outercircles[i].radius;
	}
	//
	result.innercirclesnum = innercircles.size();
	result.innercircles = new ccInsCircle[result.innercirclesnum];
	for (int i = 0; i < result.innercirclesnum; i++) {
		result.innercircles[i].CenterX = innercircles[i].center.x;
		result.innercircles[i].CenterY = innercircles[i].center.y;
		result.innercircles[i].Radius = innercircles[i].radius;
	}
	//[7]
	result.minareaboundingboxesnum = minareaboundingboxes.size();
	result.minareaboundingboxes = new ccInsRotatedRect[result.minareaboundingboxesnum];
	for (int i = 0; i < result.minareaboundingboxesnum; i++) {
		result.minareaboundingboxes[i].CenterX = minareaboundingboxes[i].center.x;
		result.minareaboundingboxes[i].CenterY = minareaboundingboxes[i].center.y;
		result.minareaboundingboxes[i].SideXLength = minareaboundingboxes[i].size.width;
		result.minareaboundingboxes[i].SideYLength = minareaboundingboxes[i].size.height;
		result.minareaboundingboxes[i].Rotation = minareaboundingboxes[i].angle;
	}
	//
	result.boundingboxessnum = boundingboxes.size();
	result.boundingboxes = new ccInsRectangle[result.boundingboxessnum];
	for (int i = 0; i < result.boundingboxessnum; i++) {
		result.boundingboxes[i].X = boundingboxes[i].x;
		result.boundingboxes[i].Y = boundingboxes[i].y;
		result.boundingboxes[i].Width = boundingboxes[i].width;
		result.boundingboxes[i].Height = boundingboxes[i].height;
	}

	//[7]
	result.contoursnum = contoursselect.size();
	result.Labelsofcontours = new int[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.Labelsofcontours[i] = Labelsofcontours[i];
	}
	//[8]
	result.contours = new contour[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.contours[i].contourlength = contoursselect[i].size();
		result.contours[i].contour = new ccInsPoint[result.contours[i].contourlength];
		for (int j = 0; j < result.contours[i].contourlength; j++) {
			result.contours[i].contour[j].X = contoursselect[i][j].x;
			result.contours[i].contour[j].Y = contoursselect[i][j].y;
		}
	}



	return true;

}







extern "C" DLL_API  bool Run_DetectMETmold_2(InsDetectMETHole *tool, ccInsImage inputimage, int binarythreshlow, int binarythreshhigh, int areathresh,
	int disthrelow, int disthrehigh, double radiusreference, double angleReference, int bordershieldsize, int resultacceptrange, int unionsize,
	int Ifcountfitcircle, int Ifcountoutercircle, int Ifcountinnercircle, int Ifcountminareaboundingboxes, int Ifcountboundingboxes,
	InsDetectMETMoldResult& result) {
	//【1】
	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	//【2】
	vector<cv::Point2d> RightCenters;
	vector<cv::Point2d> LossCenters;
	vector<cv::Point2d> WrongCenters;
	vector<cv::Point2d> StandardCenters;
	vector<int> Labelsofcontours;
	vector<InsLine> lines;
	//
	vector<vector<cv::Point>> contoursselect;
	vector<vector<cv::Point>> contoursselect_inner;
	//
	vector<cv::Vec2i> RightCenters_labels;
	vector<cv::Vec2i> LossCenters_labels;
	vector<cv::Vec2i> StandardCenters_labels;
	//
	vector<int> RightCentersIndex;
	vector<int> WrongCentersIndex;
	//
	vector<InsCircle> fitcircles;
	vector<InsCircle> outercircles;
	vector<InsCircle> innercircles;
	//
	vector<InsRectangleAffine> minareaboundingboxes;
	vector<InsRectangle> boundingboxes;
	//
	int flag0 = tool->Run_union_metmold(imageinput, binarythreshlow, binarythreshhigh, areathresh, disthrelow, disthrehigh,
		radiusreference, angleReference, bordershieldsize, resultacceptrange, unionsize,
		contoursselect, contoursselect_inner, Labelsofcontours,
		RightCenters, RightCenters_labels, RightCentersIndex,
		LossCenters, LossCenters_labels,
		WrongCenters, WrongCentersIndex,
		StandardCenters, StandardCenters_labels,
		lines,
		Ifcountfitcircle, fitcircles,
		Ifcountoutercircle, outercircles,
		Ifcountinnercircle, innercircles,
		Ifcountminareaboundingboxes, minareaboundingboxes,
		Ifcountboundingboxes, boundingboxes
	);

	if (flag0 == 0) {
		return false;
	}



	//【3】
	//[1]
	result.RightCentersnum = RightCenters.size();
	//
	result.RightCenters = new ccInsPoint[result.RightCentersnum];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters[i].X = RightCenters[i].x;
		result.RightCenters[i].Y = RightCenters[i].y;
	}
	//
	//
	result.RightCenters_indexes = new int[result.RightCentersnum];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters_indexes[i] = RightCentersIndex[i];
	}
	//
	result.RightCenters_labels = new int[result.RightCentersnum * 2];
	for (int i = 0; i < result.RightCentersnum; i++) {
		result.RightCenters_labels[i * 2] = RightCenters_labels[i][0];
		result.RightCenters_labels[i * 2 + 1] = RightCenters_labels[i][1];
	}
	//[2]
	result.LossCentersnum = LossCenters.size();
	//
	result.LossCenters = new ccInsPoint[result.LossCentersnum];
	for (int i = 0; i < result.LossCentersnum; i++) {
		result.LossCenters[i].X = LossCenters[i].x;
		result.LossCenters[i].Y = LossCenters[i].y;
	}
	//
	result.LossCenters_labels = new int[result.LossCentersnum * 2];
	for (int i = 0; i < result.LossCentersnum; i++) {
		result.LossCenters_labels[i * 2] = LossCenters_labels[i][0];
		result.LossCenters_labels[i * 2 + 1] = LossCenters_labels[i][1];
	}
	//[3]
	result.WrongCentersnum = WrongCenters.size();
	//
	result.WrongCenters = new ccInsPoint[result.WrongCentersnum];
	for (int i = 0; i < result.WrongCentersnum; i++) {
		result.WrongCenters[i].X = WrongCenters[i].x;
		result.WrongCenters[i].Y = WrongCenters[i].y;
	}
	//
	result.WrongCenters_indexes = new int[result.WrongCentersnum];
	for (int i = 0; i < result.WrongCentersnum; i++) {
		result.WrongCenters_indexes[i] = WrongCentersIndex[i];
	}
	//[4]
	result.StandardCentersnum = StandardCenters.size();
	//
	result.StandardCenters = new ccInsPoint[result.StandardCentersnum];
	for (int i = 0; i < result.StandardCentersnum; i++) {
		result.StandardCenters[i].X = StandardCenters[i].x;
		result.StandardCenters[i].Y = StandardCenters[i].y;
	}
	//
	result.StandardCenters_labels = new int[result.StandardCentersnum * 2];
	for (int i = 0; i < result.StandardCentersnum; i++) {
		result.StandardCenters_labels[i * 2] = StandardCenters_labels[i][0];
		result.StandardCenters_labels[i * 2 + 1] = StandardCenters_labels[i][1];
	}
	//[5]
	result.linesnum = lines.size();
	result.lines = new ccInsLine[result.linesnum];
	for (int i = 0; i < result.linesnum; i++) {
		result.lines[i].X = lines[i].start.x;
		result.lines[i].Y = lines[i].start.y;
		result.lines[i].Rotation = lines[i].angle;

	}
	
	//[7]
	result.contoursnum = contoursselect.size();
	result.Labelsofcontours = new int[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.Labelsofcontours[i] = Labelsofcontours[i];
	}
	//[8]
	result.contours = new contour[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.contours[i].contourlength = contoursselect[i].size();
		result.contours[i].contour = new ccInsPoint[result.contours[i].contourlength];
		for (int j = 0; j < result.contours[i].contourlength; j++) {
			result.contours[i].contour[j].X = contoursselect[i][j].x;
			result.contours[i].contour[j].Y = contoursselect[i][j].y;
		}
	}
	//[8]
	result.contours_inner = new contour[result.contoursnum];
	for (int i = 0; i < result.contoursnum; i++) {
		result.contours_inner[i].contourlength = contoursselect_inner[i].size();
		result.contours_inner[i].contour = new ccInsPoint[result.contours_inner[i].contourlength];
		for (int j = 0; j < result.contours_inner[i].contourlength; j++) {
			result.contours_inner[i].contour[j].X = contoursselect_inner[i][j].x;
			result.contours_inner[i].contour[j].Y = contoursselect_inner[i][j].y;
		}
	}


	return true;

}










extern "C" DLL_API  bool GetUnionContourFromImage(InsDetectMETHole *tool, ccInsImage inputimage, int binarythreshlow, int binarythreshhigh, int areathresh, double radiusreference,
	int unionsize, contour*& contours, int& contoursnum)
{
	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	vector<vector<cv::Point>> contoursselect;
	//
	tool->GetUnionContourFromImage(imageinput ,  binarythreshlow,  binarythreshhigh,  areathresh,  radiusreference,
		 unionsize, contoursselect);
	//
	contoursnum = contoursselect.size();
	if (contoursnum>0) {
		contours = new contour[contoursnum];
		for (int i = 0; i < contoursnum; i++) {
			contours[i].contourlength = contoursselect[i].size();
			contours[i].contour = new ccInsPoint[contours[i].contourlength];
			for (int j = 0; j < contours[i].contourlength; j++) {
				contours[i].contour[j].X = contoursselect[i][j].x;
				contours[i].contour[j].Y = contoursselect[i][j].y;
			}
		}
	}
	return true;
}



extern "C" DLL_API  bool CountIntervalWidth(InsDetectMETHole *tool, ccInsImage inputimage, int binarythresh, int areathresh, int pitchsize, 
	double radiusreference, double angleReference ,
	IN ccInsPoint* LossCenters, IN int* LossCenters_labels,int LossCentersNums,
	IN ccInsPoint* RightCenters, int RightCentersNums,
	OUT ccInsLine&ccline1result, OUT ccInsLine&ccline2result, OUT ccInsPoint &ccpoint1result, OUT  ccInsPoint &ccpoint2result, OUT double& IntervalWidth) 
{
	//////【1】原始版本
	////[1]
	//cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	////
	//vector<cv::Point2d> LossCenters_ins(LossCentersNums);
	//vector<cv::Vec2i> LossCenterLabels_ins(LossCentersNums);
	//vector<cv::Point2d> RightCenters_ins(RightCentersNums);
	//for (int i = 0; i < LossCentersNums; i++) {
	//	LossCenters_ins[i] = { LossCenters[i].X, LossCenters[i].Y };
	//	//
	//	LossCenterLabels_ins[i] = { LossCenters_labels[i * 2],LossCenters_labels[i * 2 + 1] };
	//}
	//for (int i = 0; i < RightCentersNums; i++) {
	//	RightCenters_ins[i] = { RightCenters[i].X, RightCenters[i].Y };
	//}
	////[2]
	////InsLine line1result, line2result;
	////cv::Point point1result, point2result;
	////tool->countIntervalWidth(imageinput, binarythresh, areathresh, pitchsize, radiusreference, angleReference,
	////	line1result, line2result, point1result, point2result, IntervalWidth,  LossCenters_ins, LossCenterLabels_ins,
	////	RightCenters_ins);
	//int Ifgetxgap=1, Ifgetygap=1;
	//InsLine line1result_x, line2result_x, line1result_y, line2result_y;
	//cv::Point point1result_x, point2result_x, point1result_y, point2result_y;
	//double IntervalWidth_x, IntervalWidth_y;
	////tool->countIntervalWidth(imageinput, binarythresh, areathresh, pitchsize, radiusreference, angleReference,
	////	Ifgetxgap, line1result_x, line2result_x, point1result_x, point2result_x, IntervalWidth_x,
	////	Ifgetygap, line1result_y, line2result_y, point1result_y, point2result_y, IntervalWidth_y,
	////	LossCenters_ins, LossCenterLabels_ins, RightCenters_ins);
	////[3]
	//ccline1result.X = line1result_x.start.x;
	//ccline1result.Y = line1result_x.start.y;
	//ccline1result.Rotation = line1result_x.angle;
	////
	//ccline2result.X = line2result_x.start.x;
	//ccline2result.Y = line2result_x.start.y;
	//ccline2result.Rotation = line2result_x.angle;
	////
	//ccpoint1result.X = point1result_x.x;
	//ccpoint1result.Y = point1result_x.y;
	////
	//ccpoint2result.X = point2result_x.x;
	//ccpoint2result.Y = point2result_x.y;
	




	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);
	//
	vector<GapResult> gapresults_v;
	tool->countIntervalWidth(imageinput, binarythresh, areathresh, pitchsize, radiusreference, angleReference,
		gapresults_v);
	//
	if (gapresults_v.size()>0) {
		ccline1result.X = gapresults_v[0].line1result.start.x;
		ccline1result.Y = gapresults_v[0].line1result.start.y;
		ccline1result.Rotation = gapresults_v[0].line1result.angle;
		//
		ccline2result.X = gapresults_v[0].line2result.start.x;
		ccline2result.Y = gapresults_v[0].line2result.start.y;
		ccline2result.Rotation = gapresults_v[0].line2result.angle;
		//
		ccpoint1result.X = gapresults_v[0].point1result.x;
		ccpoint1result.Y = gapresults_v[0].point1result.y;
		//
		ccpoint2result.X = gapresults_v[0].point2result.x;
		ccpoint2result.Y = gapresults_v[0].point2result.y;
		//
		IntervalWidth = gapresults_v[0].IntervalWidth;
	}
	//
	return true;
}





extern "C" DLL_API  bool CountIntervalWidth_20250407(InsDetectMETHole *tool, ccInsImage inputimage, int binarythresh, int areathresh, int pitchsize,
	double radiusreference, double angleReference,
	OUT ccGapResult*&gapresults, OUT int& gapresultsize)
{
	cv::Mat imageinput(inputimage.height, inputimage.width, CV_8UC1, inputimage.data, inputimage.stride);

	//
	vector<GapResult> gapresults_v;
	tool->countIntervalWidth(imageinput, binarythresh, areathresh, pitchsize, radiusreference, angleReference,
		gapresults_v);
	//
	gapresultsize = gapresults_v.size();
	gapresults = new ccGapResult[gapresultsize];
	for (int i = 0; i < gapresultsize;i++) {
		//
		gapresults[i].IntervalWidth = gapresults_v[i].IntervalWidth;
		gapresults[i].xory = gapresults_v[i].xory;
		//
		gapresults[i].line1result.X = gapresults_v[i].line1result.start.x;
		gapresults[i].line1result.Y = gapresults_v[i].line1result.start.y;
		gapresults[i].line1result.Rotation = gapresults_v[i].line1result.angle;
		//
		gapresults[i].line2result.X = gapresults_v[i].line2result.start.x;
		gapresults[i].line2result.Y = gapresults_v[i].line2result.start.y;
		gapresults[i].line2result.Rotation = gapresults_v[i].line2result.angle;
		//
		gapresults[i].point1result.X = gapresults_v[i].point1result.x;
		gapresults[i].point1result.Y = gapresults_v[i].point1result.y;
		//
		gapresults[i].point2result.X = gapresults_v[i].point2result.x;
		gapresults[i].point2result.Y = gapresults_v[i].point2result.y;
	}


	//【3】
	return true;
}





extern "C" DLL_API  bool CountBoundingbox(InsDetectMETHole *tool, ccInsPoint* points,int pointnum,ccInsRotatedRect& minareaboundingbox, ccInsRectangle& boundingbox, double& area) {
	vector<cv::Point> points_v(pointnum);
	for (int i = 0; i < pointnum;i++) {
		points_v[i].x = points[i].X;
		points_v[i].y = points[i].Y;
	}
	//
	cv::RotatedRect rect = cv::RotatedRect(cv::Point(-1,-1),cv::Size(-1,-1),-1);
	area = -1;
	cv::Rect rect1(-1, -1, -1, -1);
	if (points_v.size()>0) {
		rect = cv::minAreaRect(points_v);
		area = cv::contourArea(points_v);
		rect1 = cv::boundingRect(points_v);
	}
	//
	minareaboundingbox.CenterX = rect.center.x;
	minareaboundingbox.CenterY = rect.center.y;
	minareaboundingbox.Rotation = DEG2RAD(rect.angle);
	minareaboundingbox.SideXLength = rect.size.width;
	minareaboundingbox.SideYLength = rect.size.height;
	//
	boundingbox.X = rect1.x;
	boundingbox.Y = rect1.y;
	boundingbox.Width = rect1.width;
	boundingbox.Height = rect1.height;
	//
	return true;
}







//extern "C" DLL_API  bool CountBoundingbox(InsDetectMETHole *tool, ccInsPoint* points, int pointnum, ccInsRotatedRect& boundingbox) {
//	vector<cv::Point> points_v(pointnum);
//	for (int i = 0; i < pointnum; i++) {
//		points_v[i].x = points[i].X;
//		points_v[i].y = points[i].Y;
//	}
//	//
//	cv::RotatedRect rect = cv::RotatedRect(cv::Point(-1, -1), cv::Size(-1, -1), -1);
//	if (points_v.size() > 0) {
//		rect = cv::minAreaRect(points_v);
//	}
//	//
//	boundingbox.CenterX = rect.center.x;
//	boundingbox.CenterY = rect.center.y;
//	boundingbox.Rotation = DEG2RAD(rect.angle);
//	boundingbox.SideXLength = rect.size.width;
//	boundingbox.SideYLength = rect.size.height;
//	//
//	return true;
//}


extern "C" DLL_API  bool CountOuterCircle(InsDetectMETHole *tool, ccInsPoint* points, int pointnum, ccInsCircle& circleresult) {
	vector<cv::Point> points_v(pointnum);
	for (int i = 0; i < pointnum; i++) {
		points_v[i].x = points[i].X;
		points_v[i].y = points[i].Y;
	}
	//
	cv::Point2f center;
	float radius;
	cv::minEnclosingCircle(points_v, center, radius);
	circleresult.CenterX = center.x;
	circleresult.CenterY = center.y;
	circleresult.Radius = radius;

	//InsCircle circle = tool->findMinEnclosingCircle(points_v);
	//circleresult.CenterX = circle.center.x;
	//circleresult.CenterY = circle.center.y;
	//circleresult.Radius = circle.radius;
	//
	return true;
}

extern "C" DLL_API  bool CountInnerCircle(InsDetectMETHole *tool, ccInsPoint* points, int pointnum, ccInsCircle& circleresult) {
	vector<cv::Point> points_v(pointnum);
	for (int i = 0; i < pointnum; i++) {
		points_v[i].x = points[i].X;
		points_v[i].y = points[i].Y;
	}
	//
	InsCircle circle = tool->countmaxcircle(points_v);
	//
	circleresult.CenterX = circle.center.x;
	circleresult.CenterY = circle.center.y;
	circleresult.Radius = circle.radius;
	//
	return true;
}

extern "C" DLL_API  bool CountFitCircle(InsDetectMETHole *tool, ccInsPoint* points, int pointnum, ccInsCircle& circleresult) {
	//if (points==NULL) {
	//	return false;
	//}
	//
	vector<cv::Point> points_v(pointnum);
	for (int i = 0; i < pointnum; i++) {
		points_v[i].x = points[i].X;
		points_v[i].y = points[i].Y;
	}
	//
	cv::Point2d pdCenter; double dRadius;
	bool flag = tool->FitCircleWithLeastSquare(points_v, pdCenter, dRadius);
	//
	circleresult.CenterX = pdCenter.x;
	circleresult.CenterY = pdCenter.y;
	circleresult.Radius = dRadius;
	//
	return true;
}












extern "C" DLL_API  void DestroyDetectMETholeResult(InsDetectMETHoleResult &result) {

	//[1]
	if (result.WrongCenters!=nullptr) {
		delete[] result.WrongCenters;
	}
	result.WrongCenters = nullptr;
	//
	if (result.WrongCenters_indexes != nullptr) {
		delete[] result.WrongCenters_indexes;
	}
	result.WrongCenters_indexes = nullptr;
	//[2]
	if (result.LossCenters != nullptr) {
		delete[] result.LossCenters;
	}	
	result.LossCenters = nullptr;
	//
	if (result.LossCenters_labels != nullptr) {
		delete[] result.LossCenters_labels;
	}
	result.LossCenters_labels = nullptr;
	//[3]
	if (result.RightCenters != nullptr) {
		delete[] result.RightCenters;
	}
	result.RightCenters = nullptr;	
	//
	if (result.RightCenters_labels != nullptr) {
		delete[] result.RightCenters_labels;
	}
	result.RightCenters_labels = nullptr;
	//
	if (result.RightCenters_indexes != nullptr) {
		delete[] result.RightCenters_indexes;
	}
	result.RightCenters_indexes = nullptr;
	//[4]
	if (result.StandardCenters != nullptr) {
		delete[] result.StandardCenters;
	}
	result.StandardCenters = nullptr;
	//
	if (result.StandardCenters_labels != nullptr) {
		delete[] result.StandardCenters_labels;
	}
	result.StandardCenters_labels = nullptr;
	//[5]
	if (result.lines != nullptr) {
		delete[] result.lines;
	}
	result.lines = nullptr;
	//[6]
	if (result.fitcircles != nullptr) {
		delete[] result.fitcircles;
	}
	result.fitcircles = nullptr;
	//
	if (result.outercircles != nullptr) {
		delete[] result.outercircles;
	}
	result.outercircles = nullptr;
	//
	if (result.innercircles != nullptr) {
		delete[] result.innercircles;
	}
	result.innercircles = nullptr;
	//[7]
	if (result.minareaboundingboxes != nullptr) {
		delete[] result.minareaboundingboxes;
	}
	result.minareaboundingboxes = nullptr;
	//
	if (result.boundingboxes != nullptr) {
		delete[] result.boundingboxes;
	}
	result.boundingboxes = nullptr;
	//[7]
	if (result.Labelsofcontours != nullptr) {
		delete[] result.Labelsofcontours;
	}
	result.Labelsofcontours = nullptr;
	//[8]
	for (int i = 0; i < result.contoursnum;i++) {
		if (result.contours[i].contour != nullptr) {
			delete[] result.contours[i].contour;
		}
		result.contours[i].contour = nullptr;
	}
	//[9]
	if (result.contours != nullptr) {
		delete[] result.contours;
	}
	result.contours = nullptr;
	//
	return;
}



extern "C" DLL_API  void DestroyDetectMETmoldResult(InsDetectMETMoldResult &result) {

	//[1]
	if (result.WrongCenters != nullptr) {
		delete[] result.WrongCenters;
	}
	result.WrongCenters = nullptr;
	//
	if (result.WrongCenters_indexes != nullptr) {
		delete[] result.WrongCenters_indexes;
	}
	result.WrongCenters_indexes = nullptr;
	//[2]
	if (result.LossCenters != nullptr) {
		delete[] result.LossCenters;
	}
	result.LossCenters = nullptr;
	//
	if (result.LossCenters_labels != nullptr) {
		delete[] result.LossCenters_labels;
	}
	result.LossCenters_labels = nullptr;
	//[3]
	if (result.RightCenters != nullptr) {
		delete[] result.RightCenters;
	}
	result.RightCenters = nullptr;
	//
	if (result.RightCenters_labels != nullptr) {
		delete[] result.RightCenters_labels;
	}
	result.RightCenters_labels = nullptr;
	//
	if (result.RightCenters_indexes != nullptr) {
		delete[] result.RightCenters_indexes;
	}
	result.RightCenters_indexes = nullptr;
	//[4]
	if (result.StandardCenters != nullptr) {
		delete[] result.StandardCenters;
	}
	result.StandardCenters = nullptr;
	//
	if (result.StandardCenters_labels != nullptr) {
		delete[] result.StandardCenters_labels;
	}
	result.StandardCenters_labels = nullptr;
	//[5]
	if (result.lines != nullptr) {
		delete[] result.lines;
	}
	result.lines = nullptr;
	//[7]
	if (result.Labelsofcontours != nullptr) {
		delete[] result.Labelsofcontours;
	}
	result.Labelsofcontours = nullptr;
	//[8]
	for (int i = 0; i < result.contoursnum; i++) {
		//
		if (result.contours[i].contour != nullptr) {
			delete[] result.contours[i].contour;
		}
		result.contours[i].contour = nullptr;
		//
		if (result.contours_inner[i].contour != nullptr) {
			delete[] result.contours_inner[i].contour;
		}
		result.contours_inner[i].contour = nullptr;
	}
	//[9]
	if (result.contours != nullptr) {
		delete[] result.contours;
	}
	result.contours = nullptr;
	//[9]
	if (result.contours_inner != nullptr) {
		delete[] result.contours_inner;
	}
	result.contours_inner = nullptr;
	//
	return;
}





extern "C" DLL_API  void Destroycontours(contour* contours,int contoursnum) {
	//
	for (int i = 0; i < contoursnum; i++) {
		if (contours[i].contour != nullptr) {
			delete[] contours[i].contour;
		}
		contours[i].contour = nullptr;
	}
	//
	if (contours != nullptr) {
		delete[] contours;
	}
	contours = nullptr;
	//
	return;
}


extern "C" DLL_API  void DestroyGapResults(ccGapResult* gapresults) {
	if(gapresults != nullptr) {
		delete[] gapresults;
	}
	gapresults = nullptr;
}