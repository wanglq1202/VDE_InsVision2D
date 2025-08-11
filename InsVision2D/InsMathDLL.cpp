#include"pch.h"
#include"InsMath.h"




extern "C" CoreDLL_API void CreateInsMathInstance(InsMath *& insmath)
{
	insmath = new InsMath();
}


extern "C" CoreDLL_API void DestroyInsMathInstance(InsMath *insmath)
{
	if (insmath != NULL)
		delete insmath;
}



extern "C" CoreDLL_API double normalizeAngle(InsMath *insmath, double angle) {
	return insmath->normalizeAngle(angle);
}



extern "C" CoreDLL_API double normalizeAngle_2PI(InsMath *insmath, double angle) {
	return insmath->normalizeAngle_2PI(angle);
}








extern "C" CoreDLL_API double ccAngleLineLine(InsMath *insmath, ccInsLine lineA, ccInsLine lineB) {
	return insmath->AngleLineLine(InsLine(cv::Point2d(lineA.X, lineA.Y), lineA.Rotation), InsLine(cv::Point2d(lineB.X, lineB.Y), lineB.Rotation));
}


extern "C" CoreDLL_API double ccAnglePointPoint(InsMath *insmath, double startX, double startY, double endX, double endY) {
	return insmath->AnglePointPoint( startX,  startY,  endX,  endY);
}


extern "C" CoreDLL_API ccInsLine ccCreateLineBisectingPointPoint(InsMath *insmath, double startX, double startY, double endX, double endY) {
	InsLine lineresult = insmath->CreateLineBisectingPointPoint(startX,  startY,  endX,  endY);
	//
	ccInsLine cclineresult;
	cclineresult.X = lineresult.start.x;
	cclineresult.Y = lineresult.start.y;
	cclineresult.Rotation = lineresult.angle;
	return cclineresult;
}



extern "C" CoreDLL_API ccInsLine ccCreateLineParallel(InsMath *insmath, double x, double y, ccInsLine line) {
	InsLine lineresult = insmath->CreateLineParallel(x,y,InsLine(cv::Point2d(line.X, line.Y), line.Rotation));
	//
	ccInsLine cclineresult;
	cclineresult.X = lineresult.start.x;
	cclineresult.Y = lineresult.start.y;
	cclineresult.Rotation = lineresult.angle;
	return cclineresult;
}


extern "C" CoreDLL_API ccInsLine ccCreateLinePerpendicular(InsMath *insmath, double x, double y, ccInsLine line) {
	InsLine lineresult = insmath->CreateLinePerpendicular(x, y, InsLine(cv::Point2d(line.X, line.Y), line.Rotation));
	//
	ccInsLine cclineresult;
	cclineresult.X = lineresult.start.x;
	cclineresult.Y = lineresult.start.y;
	cclineresult.Rotation = lineresult.angle;
	return cclineresult;
}



extern "C" CoreDLL_API ccInsLineSegment ccCreateSegmentByAveragingSegments(InsMath *insmath, ccInsLineSegment segmentA, ccInsLineSegment segmentB) {
	InsLineSegment linesegmentresult = insmath->CreateSegmentByAveragingSegments(InsLineSegment(segmentA.StartX, segmentA.StartY, segmentA.EndX, segmentA.EndY), InsLineSegment(segmentB.StartX, segmentB.StartY, segmentB.EndX, segmentB.EndY));
	//
	ccInsLineSegment cclinesegmentresult;
	cclinesegmentresult.StartX = linesegmentresult.start.x;
	cclinesegmentresult.StartY = linesegmentresult.start.y;
	cclinesegmentresult.EndX = linesegmentresult.end.x;
	cclinesegmentresult.EndY = linesegmentresult.end.y;
	return cclinesegmentresult;
}



extern "C" CoreDLL_API double ccDistanceCircleCircle(InsMath *insmath, ccInsCircle circleA, ccInsCircle circleB, double& circleAX, double& circleAY, double& circleBX, double& circleBY) {
	return insmath->DistanceCircleCircle(InsCircle(circleA.CenterX, circleA.CenterY, circleA.Radius), InsCircle(circleB.CenterX, circleB.CenterY, circleB.Radius), circleAX, circleAY,  circleBX,  circleBY);
}


extern "C" CoreDLL_API double ccDistanceLineCircle(InsMath *insmath, ccInsLine line, ccInsCircle circle, double&  lineX, double&  lineY, double&  circleX, double&  circleY) {
	return insmath->DistanceLineCircle(InsLine(line.X, line.Y, line.Rotation), InsCircle(circle.CenterX, circle.CenterY, circle.Radius),   lineX,  lineY,   circleX,   circleY);
}



extern "C" CoreDLL_API double ccDistanceLineEllipse(InsMath *insmath, ccInsLine line, ccInsEllipse ellipse, double& lineX, double& lineY, double& ellipseX, double& ellipseY) {
	return insmath->DistanceLineEllipse(InsLine(line.X, line.Y, line.Rotation), InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation),  lineX,  lineY,  ellipseX,  ellipseY);
}


extern "C" CoreDLL_API double ccDistancePointCircle(InsMath *insmath, double x, double y, ccInsCircle circle, double& circleX, double& circleY) {
	return insmath->DistancePointCircle(x, y, InsCircle(circle.CenterX, circle.CenterY, circle.Radius), circleX, circleY);
}



extern "C" CoreDLL_API double ccDistancePointEllipse(InsMath *insmath, double x, double y, ccInsEllipse ellipse, double& ellipseX, double& ellipseY) {
	return insmath->DistancePointEllipse(x,y, InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), ellipseX, ellipseY);
}



extern "C" CoreDLL_API double ccDistancePointLine(InsMath *insmath, double x, double y, ccInsLine line, double& lineX, double& lineY) {
	return insmath->DistancePointLine( x,  y, InsLine(line.X, line.Y, line.Rotation),  lineX,  lineY);
}



extern "C" CoreDLL_API double ccDistancePointPoint(InsMath *insmath, double startX, double startY, double endX, double endY, double& angle) {
	return insmath->DistancePointPoint(startX,  startY,  endX,  endY,  angle);
}



extern "C" CoreDLL_API double ccDistancePointSegment(InsMath *insmath, double x, double y, ccInsLineSegment segment, double& segmentX, double& segmentY) {
	return insmath->DistancePointSegment(x,  y, InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), segmentX, segmentY);
}



extern "C" CoreDLL_API double ccDistanceSegmentCircle(InsMath *insmath, ccInsLineSegment segment, ccInsCircle circle, double& segmentX, double& segmentY, double& circleX, double& circleY) {
	return insmath->DistanceSegmentCircle(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), InsCircle(circle.CenterX, circle.CenterY, circle.Radius), segmentX, segmentY, circleX, circleY);
}




extern "C" CoreDLL_API double ccDistanceSegmentEllipse(InsMath *insmath, ccInsLineSegment segment, ccInsEllipse ellipse, double& segmentX, double& segmentY, double& ellipseX, double& ellipseY) {
	return insmath->DistanceSegmentEllipse(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), segmentX, segmentY, ellipseX, ellipseY);
}


extern "C" CoreDLL_API double ccDistanceSegmentLine(InsMath *insmath, ccInsLineSegment segment, ccInsLine line, double& segmentX, double& segmentY, double& lineX, double& lineY) {
	return insmath->DistanceSegmentLine(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), InsLine(line.X, line.Y, line.Rotation), segmentX, segmentY, lineX, lineY);
}



extern "C" CoreDLL_API double ccDistanceSegmentSegment(InsMath *insmath, ccInsLineSegment segmentA, ccInsLineSegment segmentB, double& segmentAX, double& segmentAY, double& segmentBX, double& segmentBY) {
	return insmath->DistanceSegmentSegment(InsLineSegment(segmentA.StartX, segmentA.StartY, segmentA.EndX, segmentA.EndY), InsLineSegment(segmentB.StartX, segmentB.StartY, segmentB.EndX, segmentB.EndY),  segmentAX,  segmentAY,  segmentBX,  segmentBY);

}


extern "C" CoreDLL_API double ccDistanceSegmentPolygon(InsMath *insmath, ccInsLineSegment segment, ccInsPolygon polygon, double& segmentX, double& segmentY, double& polygonX, double& polygonY) {
	InsPolygon inspolygon;
	for (int i = 0; i < polygon.NumPoints;i++) {
		inspolygon.points.emplace_back(polygon.Xs[i], polygon.Ys[i]);
	}
	//
	return insmath->DistanceSegmentPolygon(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), inspolygon,  segmentX, segmentY, polygonX, polygonY);
}


extern "C" CoreDLL_API double ccDistancePointPolygon(InsMath *insmath, double x, double y, ccInsPolygon polygon, double& polygonX, double& polygonY) {
	InsPolygon inspolygon;
	for (int i = 0; i < polygon.NumPoints; i++) {
		inspolygon.points.emplace_back(polygon.Xs[i], polygon.Ys[i]);
	}
	//
	return insmath->DistancePointPolygon(x,y, inspolygon,  polygonX, polygonY);
}



extern "C" CoreDLL_API double ccDistancePolygonPolygon(InsMath *insmath, ccInsPolygon polygonA, ccInsPolygon polygonB, double& polygonAX, double& polygonAY, double& polygonBX, double& polygonBY) {
	InsPolygon inspolygonA;
	for (int i = 0; i < polygonA.NumPoints; i++) {
		inspolygonA.points.emplace_back(polygonA.Xs[i], polygonA.Ys[i]);
	}
	InsPolygon inspolygonB;
	for (int i = 0; i < polygonB.NumPoints; i++) {
		inspolygonB.points.emplace_back(polygonB.Xs[i], polygonB.Ys[i]);
	}
	//
	return insmath->DistancePolygonPolygon(inspolygonA, inspolygonB, polygonAX, polygonAY, polygonBX,  polygonBY);
}




extern "C" CoreDLL_API int ccInsidePointCircle(InsMath *insmath, double x, double y, ccInsCircle circle) {
	return insmath->InsidePointCircle( x,  y, InsCircle(circle.CenterX, circle.CenterY, circle.Radius));
}


extern "C" CoreDLL_API int ccInsidePointEllipse(InsMath *insmath, double x, double y, ccInsEllipse ellipse) {
	return insmath->InsidePointEllipse(x, y, InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation));
}


extern "C" CoreDLL_API int ccIntersectCircleCircle(InsMath *insmath, ccInsCircle circleA, ccInsCircle circleB, int& numPoints, double& x0, double& y0, double& x1, double& y1, double& x2, double& y2, double& x3, double& y3) {
	return insmath->IntersectCircleCircle(InsCircle(circleA.CenterX, circleA.CenterY, circleA.Radius), InsCircle(circleB.CenterX, circleB.CenterY, circleB.Radius),  numPoints,  x0,  y0,  x1,  y1,  x2, y2,  x3,  y3);
}

extern "C" CoreDLL_API int ccIntersectLineCircle(InsMath *insmath, ccInsLine line, ccInsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	return insmath->IntersectLineCircle(InsLine(line.X, line.Y, line.Rotation), InsCircle(circle.CenterX, circle.CenterY, circle.Radius),  numPoints,  x0,  y0,  x1,  y1);
}


extern "C" CoreDLL_API int ccIntersectLineEllipse(InsMath *insmath, ccInsLine line, ccInsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	return insmath->IntersectLineEllipse(InsLine(line.X, line.Y, line.Rotation), InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), numPoints, x0, y0, x1, y1);
}


extern "C" CoreDLL_API int ccIntersectLineLine(InsMath *insmath, ccInsLine lineA, ccInsLine lineB, int& numPoints, double& x, double& y, double& angle) {
	return insmath->IntersectLineLine(InsLine(lineA.X, lineA.Y, lineA.Rotation), InsLine(lineB.X, lineB.Y, lineB.Rotation), numPoints, x, y,angle);
}



extern "C" CoreDLL_API int ccIntersectSegmentCircle(InsMath *insmath, ccInsLineSegment segment, ccInsCircle circle, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	return insmath->IntersectSegmentCircle(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), InsCircle(circle.CenterX, circle.CenterY, circle.Radius), numPoints, x0, y0, x1, y1);
}


extern "C" CoreDLL_API int ccIntersectSegmentEllipse(InsMath *insmath, ccInsLineSegment segment, ccInsEllipse ellipse, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	return insmath->IntersectSegmentEllipse(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), numPoints, x0, y0, x1, y1);
}


extern "C" CoreDLL_API int ccIntersectSegmentLine(InsMath *insmath, ccInsLineSegment segment, ccInsLine line, int& numPoints, double& x, double& y) {
	return  insmath->IntersectSegmentLine(InsLineSegment(segment.StartX, segment.StartY, segment.EndX, segment.EndY), InsLine(line.X, line.Y, line.Rotation),  numPoints,  x,  y);
}


extern "C" CoreDLL_API int ccIntersectSegmentSegment(InsMath *insmath, ccInsLineSegment segmentA, ccInsLineSegment segmentB, int& numPoints, double& x, double& y) {
	return insmath->IntersectSegmentSegment(InsLineSegment(segmentA.StartX, segmentA.StartY, segmentA.EndX, segmentA.EndY), InsLineSegment(segmentB.StartX, segmentB.StartY, segmentB.EndX, segmentB.EndY), numPoints, x, y);
}




extern "C" CoreDLL_API double ccDistanceEllipseEllipse(InsMath *insmath, ccInsEllipse ellipseA, ccInsEllipse ellipseB, double& ellipseAX, double& ellipseAY, double& ellipseBX, double& ellipseBY) {
	ellipseAX = MinDouble;
	ellipseAY = MinDouble;
	ellipseBX = MinDouble;
	ellipseBY = MinDouble;
	return MinDouble;
}


extern "C" CoreDLL_API int ccIntersectEllipseEllipse(InsMath *insmath, ccInsEllipse ellipseA, ccInsEllipse ellipseB, int& numPoints, double& x0, double& y0, double& x1, double& y1) {
	numPoints = 0;
	x0 = MinDouble;
	y0 = MinDouble;
	x1 = MinDouble; 
	y1 = MinDouble;
	return false;
}


extern "C" CoreDLL_API int ccIsCircle(InsMath *insmath, ccInsEllipse ellipse, double radiothresh, ccInsCircle& circletrans) {
	InsCircle ins_circletrans;
	int flag = insmath->IsCircle(InsEllipse(ellipse.CenterX, ellipse.CenterY, ellipse.RadiusX, ellipse.RadiusY, ellipse.Rotation), radiothresh,ins_circletrans);
	//
	circletrans.CenterX = ins_circletrans.center.x;
	circletrans.CenterY = ins_circletrans.center.y;
	circletrans.Radius = ins_circletrans.radius;
	return flag;
}


extern "C" CoreDLL_API int ccBoundingbox_Polygon(InsMath *insmath, ccInsPolygon InputPolygon, ccInsRectangle&  boundingbox) {
	InsPolygon inspolygonA;
	for (int i = 0; i < InputPolygon.NumPoints; i++) {
		inspolygonA.points.emplace_back(InputPolygon.Xs[i], InputPolygon.Ys[i]);
	}
	//
	InsRectangle rectangle;
	int flag = insmath->Boundingbox_Polygon(inspolygonA,rectangle);
	if (flag) {
		boundingbox.X = rectangle.x;
		boundingbox.Y = rectangle.y;
		boundingbox.Width = rectangle.width;
		boundingbox.Height = rectangle.height;
	}
	else {
		return 0;
	}
}


extern "C" CoreDLL_API int ccBoundingbox_RectangleAffine(InsMath *insmath, ccInsAffinedRect InputRotatedRect, ccInsRectangle&  boundingbox) {
	//
	InsRectangle rectangle;
	int flag = insmath->Boundingbox_RectangleAffine(InsRectangleAffine(InputRotatedRect.CenterX, InputRotatedRect.CenterY, InputRotatedRect.SideXLength, InputRotatedRect.SideYLength, InputRotatedRect.Rotation), rectangle);
	if (flag) {
		boundingbox.X = rectangle.x;
		boundingbox.Y = rectangle.y;
		boundingbox.Width = rectangle.width;
		boundingbox.Height = rectangle.height;
	}
	else {
		return 0;
	}
}


extern "C" CoreDLL_API int ccBoundingbox_Ellipse(InsMath *insmath, ccInsEllipse InputEllipse, ccInsRectangle&  boundingbox) {
	//
	InsRectangle rectangle;
	int flag = insmath->Boundingbox_Ellipse(InsEllipse(InputEllipse.CenterX, InputEllipse.CenterY, InputEllipse.RadiusX, InputEllipse.RadiusY, InputEllipse.Rotation), rectangle);
	if (flag) {
		boundingbox.X = rectangle.x;
		boundingbox.Y = rectangle.y;
		boundingbox.Width = rectangle.width;
		boundingbox.Height = rectangle.height;
	}
	else {
		return 0;
	}
}


extern "C" CoreDLL_API int ccBoundingbox_CircularAnnulusSection(InsMath *insmath, ccInsCircularAnnulusSection InputCircularArc, ccInsRectangle&  boundingbox) {
	//
	InsRectangle rectangle;
	int flag = insmath->Boundingbox_CircularAnnulusSection(InsCircularAnnulusSection(InputCircularArc.CenterX, InputCircularArc.CenterY, InputCircularArc.Radius,
		InputCircularArc.RadiusSpan, InputCircularArc.AngleStart, InputCircularArc.AngleSpan), rectangle);
	if (flag) {
		boundingbox.X = rectangle.x;
		boundingbox.Y = rectangle.y;
		boundingbox.Width = rectangle.width;
		boundingbox.Height = rectangle.height;
	}
	else {
		return 0;
	}
}



extern "C" CoreDLL_API int ccBoundingbox_EllipticalAnnulusSection(InsMath *insmath, ccInsEllipticalAnnulusSection InputEllipticalArc, ccInsRectangle&  boundingbox) {
	

	////²âÊÔ´úÂë
	//cv::Mat imagedisp(1000, 1000, CV_8UC1, Scalar(0));
	//double x = InputEllipticalArc.CenterX;
	//double y = InputEllipticalArc.CenterY;
	//double radiusinsidel, radiusoutsidel;
	//double radiusinsides, radiusoutsides;
	//if (InputEllipticalArc.RadiusSpan > 1) {
	//	radiusoutsidel = InputEllipticalArc.RadiusX*InputEllipticalArc.RadiusSpan;
	//	radiusinsidel = InputEllipticalArc.RadiusX;
	//	//
	//	radiusoutsides = InputEllipticalArc.RadiusY*InputEllipticalArc.RadiusSpan;
	//	radiusinsides = InputEllipticalArc.RadiusY;
	//}
	//else {
	//	radiusoutsidel = InputEllipticalArc.RadiusX;
	//	radiusinsidel = InputEllipticalArc.RadiusX*InputEllipticalArc.RadiusSpan;
	//	//
	//	radiusoutsides = InputEllipticalArc.RadiusX;
	//	radiusinsides = InputEllipticalArc.RadiusX*InputEllipticalArc.RadiusSpan;
	//}
	//double anglestart = RAD2DEG(InputEllipticalArc.AngleStart);
	//double angleend = RAD2DEG(InputEllipticalArc.AngleStart + InputEllipticalArc.AngleSpan);
	//cv::ellipse(imagedisp, Point2d(x, y), Size(radiusoutsidel, radiusoutsides),
	//	RAD2DEG(InputEllipticalArc.Rotation), anglestart - RAD2DEG(InputEllipticalArc.Rotation), angleend - RAD2DEG(InputEllipticalArc.Rotation), 1, FILLED, LINE_8);
	//cv::ellipse(imagedisp, Point2d(x, y), Size(radiusinsidel, radiusinsides),
	//	RAD2DEG(InputEllipticalArc.Rotation), 0, 360, 0, FILLED, LINE_8);

	//cv::Rect r = boundingRect(imagedisp);




	InsRectangle rectangle;
	int flag = insmath->Boundingbox_EllipticalAnnulusSection(InsEllipticalAnnulusSection(InputEllipticalArc.CenterX, InputEllipticalArc.CenterY, InputEllipticalArc.RadiusX, InputEllipticalArc.RadiusY,
		InputEllipticalArc.RadiusSpan, InputEllipticalArc.Rotation,InputEllipticalArc.AngleStart, InputEllipticalArc.AngleSpan), rectangle);
	if (flag) {
		boundingbox.X = rectangle.x;
		boundingbox.Y = rectangle.y;
		boundingbox.Width = rectangle.width;
		boundingbox.Height = rectangle.height;
		return 1;
	}
	else {
		return 0;
	}
}


extern "C" CoreDLL_API void GetNewArcToDisplay(InsMath *insmath, ccInsCircle originalcircle, double originalTheta1, double originalThetaextend,
	ccInsCircle lastcircle, double lastTheta1, double lastThetaextend,
	ccInsPoint newPoint1, 
	ccInsPoint newPoint2,ccInsCircle& newcircle, double& newTheta1, double& newThetaextend) {
	//
	InsCircle nercircleins;
	insmath->GetNewArcToDisplay(InsCircle(originalcircle.CenterX, originalcircle.CenterY, originalcircle.Radius), originalTheta1, originalThetaextend,
		InsCircle(lastcircle.CenterX, lastcircle.CenterY, lastcircle.Radius), lastTheta1, lastThetaextend,
		cv::Point2d(newPoint1.X, newPoint1.Y), cv::Point2d(newPoint2.X, newPoint2.Y), nercircleins,  newTheta1,  newThetaextend);
	//
	newcircle.CenterX = nercircleins.center.x;
	newcircle.CenterY = nercircleins.center.y;
	newcircle.Radius = nercircleins.radius;
	//
	return;

}