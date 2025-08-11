#include "pch.h"
#include"InsMap.h"



#ifdef INSVISION2D_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
#define CoreDLL_API __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
#else
#define CoreDLL_API __declspec(dllimport)  // 同上
#endif



////////////////////////////////////////////////////////////////////////////【2】
extern "C" CoreDLL_API void CreateMapInstance(MapTools *& mapTools) {
	mapTools = new MapTools();

}



extern "C" CoreDLL_API void DestroyMapInstance(MapTools *mapTools) {
	if (mapTools != NULL)
		delete mapTools;
	mapTools = nullptr;
}



//
extern "C" CoreDLL_API void SetTransformSCalingAspectRotationSkewTranslation(MapTools *mapTools, TransformMatrix transform) {

	mapTools->SetTransformSCalingAspectRotationSkewTranslation(transform);
}


extern "C" CoreDLL_API void SetTransformScalingsRotationsTranslation(MapTools *mapTools, TransformMatrix transform) {
	mapTools->SetTransformScalingsRotationsTranslation(transform);
}


extern "C" CoreDLL_API void SetTransformMatrixElementsTranslation(MapTools *mapTools, TransformMatrix transform) {
	mapTools->SetTransformMatrixElementsTranslation(transform);
}



//


extern "C" CoreDLL_API void MapAngle(MapTools *mapTools, double inputRad, double& outputRad) {
	mapTools->MapAngle(inputRad, outputRad);
}


extern "C" CoreDLL_API void MapAngles(MapTools *mapTools, double* inputRads, double*& outputRads, int inputLength) {
	vector<double> inputRads_v, outputRads_v;
	for (int i = 0; i < inputLength; i++) {
		inputRads_v.push_back(inputRads[i]);
	}
	mapTools->MapAngles(inputRads_v, outputRads_v);
	outputRads = new double[inputLength];
	for (int i = 0; i < outputRads_v.size(); i++) {
		outputRads[i] = outputRads_v[i];
	}
}


extern "C" CoreDLL_API void MapAngle_Degree(MapTools *mapTools, double inputDegree, double& outputDegree) {
	mapTools->MapAngle_Degree(inputDegree, outputDegree);
}


extern "C" CoreDLL_API void MapAngles_Degree(MapTools *mapTools, double* inputDegrees, double*& OutputDegrees, int inputLength) {
	vector<double> inputDegrees_v, OutputDegrees_v;
	for (int i = 0; i < inputLength; i++) {
		inputDegrees_v.push_back(inputDegrees[i]);
	}
	mapTools->MapAngles(inputDegrees_v, OutputDegrees_v);
	for (int i = 0; i < OutputDegrees_v.size(); i++) {
		OutputDegrees[i] = OutputDegrees_v[i];
	}
	OutputDegrees = new double[inputLength];

}


//
extern "C" CoreDLL_API void MapPoint(MapTools *mapTools, double inputPoint_x, double inputPoint_y, double& outputPoint_x, double& outputPoint_y) {
	mapTools->MapPoint(inputPoint_x, inputPoint_y, outputPoint_x, outputPoint_y);
}



extern "C" CoreDLL_API void MapPoints(MapTools *mapTools, double* inputPoints_x, double* inputPoints_y, double*& outputPoints_x, double*& outputPoints_y, int inputLength) {
	double start, time;
	start = static_cast<double>(cv::getTickCount());


	vector<double> inputPointsx, inputPointsy, outputPointsx, outputPointsy;
	for (int i = 0; i < inputLength; i++) {
		inputPointsx.push_back(inputPoints_x[i]);
		inputPointsy.push_back(inputPoints_y[i]);
	}
	mapTools->MapPoints(inputPointsx, inputPointsy, outputPointsx, outputPointsy);
	outputPoints_x = new double[inputLength];
	outputPoints_y = new double[inputLength];
	for (int i = 0; i < outputPointsx.size(); i++) {
		outputPoints_x[i] = outputPointsx[i];
		outputPoints_y[i] = outputPointsy[i];
	}
	//
	mapTools->processingtime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
}



//extern "C" CoreDLL_API void MapPoints_ccInsPoint(MapTools *mapTools, ccInsPoint* inputPoints, ccInsPoint*& outputPoints, int inputLength) {
//	double start, time;
//	start = static_cast<double>(getTickCount());
//
//
//	vector<ccInsPoint> inputPoints_(inputLength);
//	vector<ccInsPoint> outputPoints_;
//	for (int i = 0; i < inputLength; i++) {
//		inputPoints_[i] = inputPoints[i];
//	}
//	mapTools->MapPoints(inputPoints_, outputPoints_);
//	outputPoints = new ccInsPoint[inputLength];
//	for (int i = 0; i < outputPoints_.size(); i++) {
//		outputPoints[i] = outputPoints_[i];
//	}
//	//
//	mapTools->processingtime = ((double)getTickCount() - start) / getTickFrequency() * 1000;
//}



extern "C" CoreDLL_API void MapPoints_ccInsPoint(MapTools *mapTools, ccInsPoint* inputPoints, ccInsPoint*& outputPoints, int inputLength) {
	double start, time;
	start = static_cast<double>(cv::getTickCount());
	//
	outputPoints = new ccInsPoint[inputLength];
	mapTools->MapPoints(inputPoints, outputPoints, inputLength);
	//
	mapTools->processingtime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
}



//
extern "C" CoreDLL_API void MapRectangle(MapTools *mapTools, ccInsRectangle inputrectangle, ccInsAffinedRect& outRectangleAffine) {
	//double start, time;
	//start = static_cast<double>(getTickCount());
	//

	InsRectangle inputrectangleIns(inputrectangle.X - inputrectangle.Width / 2, inputrectangle.Y - inputrectangle.Height / 2, inputrectangle.Width, inputrectangle.Height);
	InsRectangleAffine outRectangleAffineIns;
	mapTools->MapRectangle(inputrectangleIns, outRectangleAffineIns);
	//
	outRectangleAffine.CenterX = outRectangleAffineIns.center.x;
	outRectangleAffine.CenterY = outRectangleAffineIns.center.y;
	outRectangleAffine.SideXLength = outRectangleAffineIns.width;
	outRectangleAffine.SideYLength = outRectangleAffineIns.height;
	outRectangleAffine.Rotation = outRectangleAffineIns.angle;
	outRectangleAffine.Skew = outRectangleAffineIns.angleslant;

}


extern "C" CoreDLL_API void MapRectangles(MapTools *mapTools, ccInsRectangle* inputrectangles, ccInsAffinedRect*& outputRectangleAffines, int inputLength) {
	double start, time;
	start = static_cast<double>(cv::getTickCount());

	//
	vector<InsRectangle> inputrectangles_Ins;
	for (int i = 0; i < inputLength; i++) {
		InsRectangle rect(inputrectangles[i].X, inputrectangles[i].Y, inputrectangles[i].Width, inputrectangles[i].Height);
		inputrectangles_Ins.push_back(rect);
	}
	//
	vector<InsRectangleAffine> outputrectangles_Ins;
	mapTools->MapRectangles(inputrectangles_Ins, outputrectangles_Ins);
	//
	outputRectangleAffines = new ccInsAffinedRect[inputLength];
	//添加面积和中心和轮廓
	for (int i = 0; i < inputLength; ++i) {
		outputRectangleAffines[i].CenterX = outputrectangles_Ins[i].center.x;
		outputRectangleAffines[i].CenterY = outputrectangles_Ins[i].center.y;
		outputRectangleAffines[i].SideXLength = outputrectangles_Ins[i].width;
		outputRectangleAffines[i].SideYLength = outputrectangles_Ins[i].height;
		outputRectangleAffines[i].Rotation = outputrectangles_Ins[i].angle;
		outputRectangleAffines[i].Skew = outputrectangles_Ins[i].angleslant;
	}

	//
	mapTools->processingtime = ((double)cv::getTickCount() - start) / cv::getTickFrequency() * 1000;
}
//

extern "C" CoreDLL_API void MapRectangleAffine(MapTools *mapTools, ccInsAffinedRect inputrectangleAffine, ccInsAffinedRect& outputRectangleAffine) {
	//double start, time;
	//start = static_cast<double>(getTickCount());
	//

	InsRectangleAffine inputrectangleAffineIns(inputrectangleAffine.CenterX, inputrectangleAffine.CenterY,
		inputrectangleAffine.SideXLength, inputrectangleAffine.SideYLength, inputrectangleAffine.Rotation, inputrectangleAffine.Skew);
	InsRectangleAffine outRectangleAffineIns;
	mapTools->MapRectangleAffine(inputrectangleAffineIns, outRectangleAffineIns);
	//
	outputRectangleAffine.CenterX = outRectangleAffineIns.center.x;
	outputRectangleAffine.CenterY = outRectangleAffineIns.center.y;
	outputRectangleAffine.SideXLength = outRectangleAffineIns.width;
	outputRectangleAffine.SideYLength = outRectangleAffineIns.height;
	outputRectangleAffine.Rotation = outRectangleAffineIns.angle;
	outputRectangleAffine.Skew = outRectangleAffineIns.angleslant;


	//
	//mapTools->processingtime = ((double)getTickCount() - start) / getTickFrequency() * 1000;
}



extern "C" CoreDLL_API void MapRectangleAffines(MapTools *mapTools, ccInsAffinedRect* inputrectangleAffines, ccInsAffinedRect*& outputRectangleAffines, int inputLength) {
	vector<InsRectangleAffine> inputrectangleAffines_Ins;
	for (int i = 0; i < inputLength; i++) {
		InsRectangleAffine rect(inputrectangleAffines[i].CenterX, inputrectangleAffines[i].CenterY,
			inputrectangleAffines[i].SideXLength, inputrectangleAffines[i].SideYLength, inputrectangleAffines[i].Rotation, inputrectangleAffines[i].Skew);
		inputrectangleAffines_Ins.push_back(rect);
	}
	//
	vector<InsRectangleAffine> outputrectangles_Ins;
	mapTools->MapRectangleAffines(inputrectangleAffines_Ins, outputrectangles_Ins);
	//
	outputRectangleAffines = new ccInsAffinedRect[inputLength];
	//添加面积和中心和轮廓
	for (int i = 0; i < inputLength; ++i) {
		outputRectangleAffines[i].CenterX = outputrectangles_Ins[i].center.x;
		outputRectangleAffines[i].CenterY = outputrectangles_Ins[i].center.y;
		outputRectangleAffines[i].SideXLength = outputrectangles_Ins[i].width;
		outputRectangleAffines[i].SideYLength = outputrectangles_Ins[i].height;
		outputRectangleAffines[i].Rotation = outputrectangles_Ins[i].angle;
		outputRectangleAffines[i].Skew = outputrectangles_Ins[i].angleslant;
	}

}


//
extern "C" CoreDLL_API void MapPolygon(MapTools *mapTools, double* inputpolygons_x, double* inputpolygons_y,
	double*& outputpolygons_x, double*& outputpolygons_y, int inputPolygonLength) {

	vector<double> inputpolygonsx, inputpolygonsy, outputpolygonsx, outputpolygonsy;
	for (int i = 0; i < inputPolygonLength; i++) {
		inputpolygonsx.push_back(inputpolygons_x[i]);
		inputpolygonsy.push_back(inputpolygons_y[i]);
	}
	mapTools->MapPolygon(inputpolygonsx, inputpolygonsy, outputpolygonsx, outputpolygonsy);
	outputpolygons_x = new double[outputpolygonsx.size()];
	outputpolygons_y = new double[outputpolygonsx.size()];
	for (int i = 0; i < outputpolygonsx.size(); i++) {
		outputpolygons_x[i] = outputpolygonsx[i];
		outputpolygons_y[i] = outputpolygonsy[i];
	}
}



extern "C" CoreDLL_API void MapPolygons(MapTools *mapTools, double* inputpolygons_x, double* inputpolygons_y,
	double*& outputpolygons_x, double*& outputpolygons_y, int* inputPolygonLength, int inputLength) {

	vector<int> inputPolygonLength_v;
	int num = 0;
	for (int i = 0; i < inputLength; i++) {
		inputPolygonLength_v.push_back(inputPolygonLength[i]);
		num += inputPolygonLength[i];
	}
	//
	vector <vector<double>> inputpolygonsx, inputpolygonsy, outputpolygonsx, outputpolygonsy;
	int index = 0;
	for (int i = 0; i < inputPolygonLength_v.size(); i++) {
		vector<double>inputpolygonx, inputpolygony;
		for (int j = 0; j < inputPolygonLength_v[i]; j++) {
			inputpolygonx.push_back(inputpolygons_x[index]);
			inputpolygony.push_back(inputpolygons_y[index]);
			index++;
		}
		inputpolygonsx.push_back(inputpolygonx);
		inputpolygonsy.push_back(inputpolygony);
	}
	//
	mapTools->MapPolygons(inputpolygonsx, inputpolygonsy, outputpolygonsx, outputpolygonsy);



	//
	outputpolygons_x = new double[num];
	outputpolygons_y = new double[num];
	//inputPolygonLength = new int[outputpolygonsx.size()];
	index = 0;
	for (int i = 0; i < outputpolygonsx.size(); i++) {
		//inputPolygonLength[i] = outputpolygonsx[i].size();
		for (int j = 0; j < outputpolygonsx[i].size(); j++) {
			outputpolygons_x[index] = outputpolygonsx[i][j];
			outputpolygons_y[index] = outputpolygonsy[i][j];
			index++;
		}
	}
}


//
extern "C" CoreDLL_API void MapCircle(MapTools *mapTools, ccInsCircle inputcircle, ccInsEllipse& outputEllipse) {

	InsCircle inputcircleIns(inputcircle.CenterX, inputcircle.CenterY, inputcircle.Radius);
	InsEllipse outputEllipseIns;
	mapTools->MapCircle(inputcircleIns, outputEllipseIns);
	//
	outputEllipse.CenterX = outputEllipseIns.Center.x;
	outputEllipse.CenterY = outputEllipseIns.Center.y;
	outputEllipse.RadiusX = outputEllipseIns.RadiusL;
	outputEllipse.RadiusY = outputEllipseIns.RadiusS;
	outputEllipse.Rotation = outputEllipseIns.angle;

}



extern "C" CoreDLL_API void MapCircles(MapTools *mapTools, ccInsCircle* inputcircles, ccInsEllipse*& outputEllipses, int inputLength) {

	vector<InsCircle> inputcircles_Ins;
	for (int i = 0; i < inputLength; i++) {
		InsCircle circle(inputcircles[i].CenterX, inputcircles[i].CenterY, inputcircles[i].Radius);
		inputcircles_Ins.push_back(circle);
	}
	//
	vector<InsEllipse> outputEllipses_Ins;
	mapTools->MapCircles(inputcircles_Ins, outputEllipses_Ins);
	//
	outputEllipses = new ccInsEllipse[inputLength];
	//添加面积和中心和轮廓
	for (int i = 0; i < inputLength; ++i) {
		outputEllipses[i].CenterX = outputEllipses_Ins[i].Center.x;
		outputEllipses[i].CenterY = outputEllipses_Ins[i].Center.y;
		outputEllipses[i].RadiusX = outputEllipses_Ins[i].RadiusL;
		outputEllipses[i].RadiusY = outputEllipses_Ins[i].RadiusS;
		outputEllipses[i].Rotation = outputEllipses_Ins[i].angle;
	}

}
//

extern "C" CoreDLL_API void MapEllipse(MapTools *mapTools, ccInsEllipse inputEllipse, ccInsEllipse& outputEllipse) {

	InsEllipse inputellipseIns(inputEllipse.CenterX, inputEllipse.CenterY, inputEllipse.RadiusX, inputEllipse.RadiusY, inputEllipse.Rotation);
	InsEllipse outputEllipseIns;
	mapTools->MapEllipse(inputellipseIns, outputEllipseIns);
	//
	outputEllipse.CenterX = outputEllipseIns.Center.x;
	outputEllipse.CenterY = outputEllipseIns.Center.y;
	outputEllipse.RadiusX = outputEllipseIns.RadiusL;
	outputEllipse.RadiusY = outputEllipseIns.RadiusS;
	outputEllipse.Rotation = outputEllipseIns.angle;

}



extern "C" CoreDLL_API void MapEllipses(MapTools *mapTools, ccInsEllipse* inputEllipses, ccInsEllipse*& outputEllipses, int inputLength) {

	vector<InsEllipse> inputellipses_Ins;
	for (int i = 0; i < inputLength; i++) {
		InsEllipse ellipse(inputEllipses[i].CenterX, inputEllipses[i].CenterY, inputEllipses[i].RadiusX, inputEllipses[i].RadiusY, inputEllipses[i].Rotation);
		inputellipses_Ins.push_back(ellipse);
	}
	//
	vector<InsEllipse> outputEllipses_Ins;
	mapTools->MapEllipses(inputellipses_Ins, outputEllipses_Ins);
	//
	outputEllipses = new ccInsEllipse[inputLength];
	//添加面积和中心和轮廓
	for (int i = 0; i < inputLength; ++i) {
		outputEllipses[i].CenterX = outputEllipses_Ins[i].Center.x;
		outputEllipses[i].CenterY= outputEllipses_Ins[i].Center.y;
		outputEllipses[i].RadiusX = outputEllipses_Ins[i].RadiusL;
		outputEllipses[i].RadiusY = outputEllipses_Ins[i].RadiusS;
		outputEllipses[i].Rotation = outputEllipses_Ins[i].angle;
	}
}


















//
extern "C" CoreDLL_API void MapCircularAnnulusSection(MapTools *mapTools, ccInsCircularAnnulusSection inputcircle, ccInsEllipticalAnnulusSection& outputEllipse) {

	InsCircularAnnulusSection inputcircleIns(inputcircle.CenterX, inputcircle.CenterY, inputcircle.Radius, inputcircle.RadiusSpan, inputcircle.AngleStart, inputcircle.AngleSpan);
	InsEllipticalAnnulusSection outputEllipseIns;
	mapTools->MapCircularAnnulusSection(inputcircleIns, outputEllipseIns);
	//
	outputEllipse.CenterX = outputEllipseIns.x;
	outputEllipse.CenterY = outputEllipseIns.y;
	outputEllipse.RadiusX = outputEllipseIns.radiusl;
	outputEllipse.RadiusY = outputEllipseIns.radiuss;
	outputEllipse.RadiusSpan = outputEllipseIns.radiusspan;
	outputEllipse.Rotation = outputEllipseIns.angle;
	outputEllipse. AngleStart = outputEllipseIns.angleStart;
	outputEllipse. AngleSpan = outputEllipseIns.angleSpan;
}



extern "C" CoreDLL_API void MapCircularAnnulusSections(MapTools *mapTools, ccInsCircularAnnulusSection* inputcircles, ccInsEllipticalAnnulusSection*& outputEllipses, int inputLength) {

	vector<InsCircularAnnulusSection> inputcircles_Ins;
	for (int i = 0; i < inputLength; i++) {
		InsCircularAnnulusSection circle(inputcircles[i].CenterX, inputcircles[i].CenterY, inputcircles[i].Radius, inputcircles[i].RadiusSpan, inputcircles[i].AngleStart, inputcircles[i].AngleSpan);
		inputcircles_Ins.push_back(circle);
	}
	//
	vector<InsEllipticalAnnulusSection> outputEllipses_Ins;
	mapTools->MapCircularAnnulusSections(inputcircles_Ins, outputEllipses_Ins);
	//
	outputEllipses = new ccInsEllipticalAnnulusSection[inputLength];
	//添加面积和中心和轮廓
	for (int i = 0; i < inputLength; ++i) {
		outputEllipses[i].CenterX = outputEllipses_Ins[i].x;
		outputEllipses[i].CenterY = outputEllipses_Ins[i].y;
		outputEllipses[i].RadiusX = outputEllipses_Ins[i].radiusl;
		outputEllipses[i].RadiusY = outputEllipses_Ins[i].radiuss;
		outputEllipses[i].RadiusSpan = outputEllipses_Ins[i].radiusspan;
		outputEllipses[i].Rotation = outputEllipses_Ins[i].angle;
		outputEllipses[i].AngleStart = outputEllipses_Ins[i].angleStart;
		outputEllipses[i].AngleSpan = outputEllipses_Ins[i].angleSpan;
	}

}
//

extern "C" CoreDLL_API void MapEllipticalAnnulusSection(MapTools *mapTools, ccInsEllipticalAnnulusSection inputEllipse, ccInsEllipticalAnnulusSection& outputEllipse) {

	InsEllipticalAnnulusSection inputellipseIns(inputEllipse.CenterX, inputEllipse.CenterY, inputEllipse.RadiusX, inputEllipse.RadiusY, inputEllipse.RadiusSpan, 
		inputEllipse.Rotation, inputEllipse.AngleStart, inputEllipse.AngleSpan);
	InsEllipticalAnnulusSection outputEllipseIns;
	mapTools->MapEllipticalAnnulusSection(inputellipseIns, outputEllipseIns);
	//
	outputEllipse.CenterX = outputEllipseIns.x;
	outputEllipse.CenterY = outputEllipseIns.y;
	outputEllipse.RadiusX = outputEllipseIns.radiusl;
	outputEllipse.RadiusY = outputEllipseIns.radiuss;
	outputEllipse.RadiusSpan = outputEllipseIns.radiusspan;
	outputEllipse.Rotation = outputEllipseIns.angle;
	outputEllipse.AngleStart = outputEllipseIns.angleStart;
	outputEllipse.AngleSpan = outputEllipseIns.angleSpan;

}



extern "C" CoreDLL_API void MapEllipticalAnnulusSections(MapTools *mapTools, ccInsEllipticalAnnulusSection* inputEllipses, ccInsEllipticalAnnulusSection*& outputEllipses, int inputLength) {

	vector<InsEllipticalAnnulusSection> inputellipses_Ins;
	for (int i = 0; i < inputLength; i++) {
		InsEllipticalAnnulusSection ellipse(inputEllipses[i].CenterX, inputEllipses[i].CenterY, inputEllipses[i].RadiusX, inputEllipses[i].RadiusY, inputEllipses[i].RadiusSpan,
			inputEllipses[i].Rotation, inputEllipses[i].AngleStart, inputEllipses[i].AngleSpan);
		inputellipses_Ins.push_back(ellipse);
	}
	//
	vector<InsEllipticalAnnulusSection> outputEllipses_Ins;
	mapTools->MapEllipticalAnnulusSections(inputellipses_Ins, outputEllipses_Ins);
	//
	outputEllipses = new ccInsEllipticalAnnulusSection[inputLength];
	//添加面积和中心和轮廓
	for (int i = 0; i < inputLength; ++i) {
		outputEllipses[i].CenterX = outputEllipses_Ins[i].x;
		outputEllipses[i].CenterY = outputEllipses_Ins[i].y;
		outputEllipses[i].RadiusX = outputEllipses_Ins[i].radiusl;
		outputEllipses[i].RadiusY = outputEllipses_Ins[i].radiuss;
		outputEllipses[i].RadiusSpan = outputEllipses_Ins[i].radiusspan;
		outputEllipses[i].Rotation = outputEllipses_Ins[i].angle;
		outputEllipses[i].AngleStart = outputEllipses_Ins[i].angleStart;
		outputEllipses[i].AngleSpan = outputEllipses_Ins[i].angleSpan;
	}
}




























//
extern "C" CoreDLL_API void MapVector(MapTools *mapTools, double x, double y, double& mappedX, double& mappedY) {

	mapTools->MapVector(x, y, mappedX, mappedY);

}



extern "C" CoreDLL_API double MapArea(MapTools *mapTools, double area) {

	return mapTools->MapArea(area);

}


struct MyTransformMatrix {
public:
	double matrix00;
	double matrix01;
	double matrix10;
	double matrix11;
	double translationx;
	double translationy;

	MyTransformMatrix(double _matrix00, double _matrix01, double _matrix10, double _matrix11, double _translationx, double _translationy) {
		matrix00 = _matrix00;
		matrix01 = _matrix01;
		matrix10 = _matrix10;
		matrix11 = _matrix11;
		translationx = _translationx;
		translationy = _translationy;
	}
};



extern "C" CoreDLL_API void InvertTransformMatrix(MyTransformMatrix MatrixInput, MyTransformMatrix& MatrixInvert) {
	Matrix<double, 3, 3> matrix_t;
	matrix_t(0, 0) = MatrixInput.matrix00;
	matrix_t(0, 1) = MatrixInput.matrix01;
	matrix_t(0, 2) = MatrixInput.translationx;
	matrix_t(1, 0) = MatrixInput.matrix10;
	matrix_t(1, 1) = MatrixInput.matrix11;
	matrix_t(1, 2) = MatrixInput.translationy;
	matrix_t(2, 0) = 0;
	matrix_t(2, 1) = 0;
	matrix_t(2, 2) = 1;
	//
	Matrix<double, 3, 3> matrix_Inverse = matrix_t.inverse();
	//
	MatrixInvert.matrix00 = matrix_Inverse(0, 0);
	MatrixInvert.matrix01 = matrix_Inverse(0, 1);
	MatrixInvert.matrix10 = matrix_Inverse(1, 0);
	MatrixInvert.matrix11 = matrix_Inverse(1, 1);
	MatrixInvert.translationx = matrix_Inverse(0, 2);
	MatrixInvert.translationy = matrix_Inverse(1, 2);

}



extern "C" CoreDLL_API void ComposeTransformMatrix(MyTransformMatrix MatrixInput1, MyTransformMatrix MatrixInputRightSide, MyTransformMatrix& MatrixCompose) {
	Matrix<double, 3, 3> matrix_t;
	matrix_t(0, 0) = MatrixInput1.matrix00;
	matrix_t(0, 1) = MatrixInput1.matrix01;
	matrix_t(0, 2) = MatrixInput1.translationx;
	matrix_t(1, 0) = MatrixInput1.matrix10;
	matrix_t(1, 1) = MatrixInput1.matrix11;
	matrix_t(1, 2) = MatrixInput1.translationy;
	matrix_t(2, 0) = 0;
	matrix_t(2, 1) = 0;
	matrix_t(2, 2) = 1;
	//
	Matrix<double, 3, 3> rightSideMatrix_t;
	rightSideMatrix_t(0, 0) = MatrixInputRightSide.matrix00;
	rightSideMatrix_t(0, 1) = MatrixInputRightSide.matrix01;
	rightSideMatrix_t(0, 2) = MatrixInputRightSide.translationx;
	rightSideMatrix_t(1, 0) = MatrixInputRightSide.matrix10;
	rightSideMatrix_t(1, 1) = MatrixInputRightSide.matrix11;
	rightSideMatrix_t(1, 2) = MatrixInputRightSide.translationy;
	rightSideMatrix_t(2, 0) = 0;
	rightSideMatrix_t(2, 1) = 0;
	rightSideMatrix_t(2, 2) = 1;
	//
	Matrix<double, 3, 3> resultMatrix = matrix_t * rightSideMatrix_t;
	//
	MatrixCompose.matrix00 = resultMatrix(0, 0);
	MatrixCompose.matrix01 = resultMatrix(0, 1);
	MatrixCompose.matrix10 = resultMatrix(1, 0);
	MatrixCompose.matrix11 = resultMatrix(1, 1);
	MatrixCompose.translationx = resultMatrix(0, 2);
	MatrixCompose.translationy = resultMatrix(1, 2);

}