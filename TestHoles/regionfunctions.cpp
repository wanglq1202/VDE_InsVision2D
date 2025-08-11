//#include"BlobApis.h"
#include <ctime>
#include <vector>
#include<opencv2/opencv.hpp>
#include"FunctionBase.h"
#include"InsMath.h"
#include"GetContours.h"
#include"ins_logger.h"
using namespace std;





int main() {
	cv::Mat inputimage1 = cv::imread("D:/2-InsTools-editor/cab-man.bmp", 0);
	cv::Mat thresholdimage1;
	cv::threshold(inputimage1, thresholdimage1, 128, 255, cv::THRESH_BINARY);
	//
	cv::Mat inputimage2 = cv::imread("D:/2-InsTools-editor/MylarSheet_dm.bmp", 0);
	cv::Mat thresholdimage2;
	cv::threshold(inputimage2, thresholdimage2, 128, 255, cv::THRESH_BINARY);
	//
	int height = max(inputimage1.rows, inputimage2.rows);
	int width = max(inputimage1.cols, inputimage2.cols);
	//
	Getcontours insgetcontoursobject;
	//
	vector<Region> region1;
	insgetcontoursobject.GetConnections_FromBinaryImage(thresholdimage1, region1, 0, 0, -1);
	cv::Mat displayregion1(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayregion1, region1);
	//
	vector<Region> region2;
	insgetcontoursobject.GetConnections_FromBinaryImage(thresholdimage2, region2, 0, 0, -1);
	cv::Mat displayregion2(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayregion2, region2);
	//

	//【1】交集
	auto tm0 = insTime(0);
	//
	vector<Region>  regionintersection;
	insgetcontoursobject.intersection(region1, region2, regionintersection);
	//
	insInfo("intersection用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayintersection(height,width,CV_8UC1);
	insgetcontoursobject.DrawConnection(displayintersection, regionintersection);


	////【2】作差
	tm0 = insTime(0);
	//
	vector<Region>  regiondifference;
	insgetcontoursobject.difference(region1, region2, regiondifference);
	//
	insInfo("difference用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displaydifference(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displaydifference, regiondifference);


	//【3】union1
	tm0 = insTime(0);
	//
	Region  regionunion1;
	insgetcontoursobject.union1(region1, regionunion1);
	//
	insInfo("union1用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayunion1(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayunion1, regionunion1);


	//【4】connection
	tm0 = insTime(0);
	//
	vector<Region>   regionconnection;
	insgetcontoursobject.connection(region1, regionconnection);
	//
	insInfo("connection用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayconnection(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayconnection, regionconnection);


	//【5】fillup
	tm0 = insTime(0);
	//
	vector<Region>   regionfillup;
	insgetcontoursobject.fill_up(region2, regionfillup);
	//
	insInfo("fillup用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayfillup(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayfillup, regionfillup);


	//【6】gethole
	tm0 = insTime(0);
	//
	vector<Region>   regionholes;
	insgetcontoursobject.getholes(region2, regionholes);
	//
	insInfo("getholes用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayholes(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayholes, regionholes);

	//【7】selectshapeproto
	tm0 = insTime(0);
	//
	vector<Region>   regionselectshapeproto;
	insgetcontoursobject.seletshapeproto(regionconnection, region2, regionselectshapeproto);
	//
	insInfo("selectshapeproto用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayselectshapeproto(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayselectshapeproto, regionselectshapeproto);

	//【8】union2
	tm0 = insTime(0);
	//
	Region  regionunion2;
	insgetcontoursobject.union2(region1, region2, regionunion2);
	//
	insInfo("union2用时, %.3f ms", insTime2(&tm0));
	//
	cv::Mat displayunion2(height, width, CV_8UC1);
	insgetcontoursobject.DrawConnection(displayunion2, regionunion2);


	return 1;
}
