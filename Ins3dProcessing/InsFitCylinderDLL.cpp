#include"pch.h"
//#include"InsFitCylinder.h"
//
//
//
//#ifdef INS3DPROCESSING_EXPORTS	// 这里将 "DLL1_EXPORTS" 替换为上一步中记录的字符串
//#define DLL_API  __declspec(dllexport)  // 这里将 "DLL1_API" 中的 "DLL1" 替换为上一步中记录的字符串的 "_EXPORT" 之前的部分（此处即为 "DLL1"）
//#else
//#define DLL_API  __declspec(dllimport)  // 同上
//#endif
//
//
//
//
//
//DLL_API void CreateFittingCylinderInstance(FittingCylinder*& tool) {
//	tool = new FittingCylinder();
//}
//
//
//DLL_API void DestroyFittingCylinderInstance(FittingCylinder* tool) {
//	if (tool != NULL)
//		delete tool;
//}
//
//
//DLL_API void SetParametersFittingCylinder(FittingCylinder* tool, double* PointsInputx, double* PointsInputy, double* PointsInputz, int numPoints, ParamNamesFittingCylinder params) {
//	vector<cv::Point3d> PointsInput(numPoints);
//	for (int i = 0; i < numPoints; i++) {
//		PointsInput[i].x = PointsInputx[i];
//		PointsInput[i].y = PointsInputy[i];
//		PointsInput[i].z = PointsInputz[i];
//	}
//	//
//	tool->SetParameters(PointsInput,params);
//}
//
//
//
//
//
////
//DLL_API bool RunFittingCylinderTool(FittingCylinder* tool, CFitCylinderResult_Ins& result) {
//	ccInsCylinder3D cylindet;
//	//
//	bool flag = tool->run();
//	//
//	result.RMS = tool->RMS;
//	result.cylinderresult.AxisPointX = tool->cylinderresult.axispoint.x;
//	result.cylinderresult.AxisPointY = tool->cylinderresult.axispoint.y;
//	result.cylinderresult.AxisPointZ = tool->cylinderresult.axispoint.z;
//	result.cylinderresult.AxisDirectionX = tool->cylinderresult.axisdirection.x;
//	result.cylinderresult.AxisDirectionY = tool->cylinderresult.axisdirection.y;
//	result.cylinderresult.AxisDirectionZ = tool->cylinderresult.axisdirection.z;
//	result.cylinderresult.Radius = tool->cylinderresult.radius;
//	result.cylinderresult.Height = 50;
//	//
//	result.Distances = new double[tool->PointsInputNums];
//	for (int i = 0; i < tool->PointsInputNums; i++) {
//		result.Distances[i] = tool->Distances[i];
//	}
//	//
//	return flag;
//}
