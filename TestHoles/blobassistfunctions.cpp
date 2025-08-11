#include "pch.h"
#include"blobassistfunctions.h"


//降序
template <typename T> vector<size_t> sort_indexes_de(vector<T> &v)
{
	vector<size_t> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](size_t i1, size_t i2) {return v[i1] > v[i2]; });//这样是降序，改成<就是升序了
	return idx;
}

//【实现1】升序
vector<int> sort_indexes_as(vector<int> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] < v[i2]; });//>是降序，改成<就是升序了
	return idx;
}


vector<int> sort_indexes_as(vector<vector<int>> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return *std::min_element(v[i1].begin(), v[i1].end()) < *std::min_element(v[i2].begin(), v[i2].end()); });//这样是降序，改成<就是升序了
	return idx;
}



vector<int> sort_indexes_de(vector<double> &v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1] > v[i2]; });//>是降序，改成<就是升序了
	return idx;
}






vector<int> sort_indexes_as_sortyet(vector<vector<int>>& v)
{
	vector<int> idx(v.size());
	iota(idx.begin(), idx.end(), 0);
	sort(idx.begin(), idx.end(),
		[&v](int i1, int i2) {return v[i1][0] < v[i2][0]; });//这样是降序，改成<就是升序了
	return idx;
}




////vector
int find_contour(vector<cv::Point>& contour, cv::Point point) {
	int x = point.x;
	int y = point.y;
	int index = 0;
	for (const cv::Point&element : contour) {
		if (element.x == x) {
			if (element.y == y) {
				return index;
			}
		}
		index++;
	}
	return -1;
}




////vector
int find_contour(vector<cv::Point>& contour, int x, int y) {
	int index = 0;
	for (const cv::Point& element : contour) {
		if (element.x == x && element.y == y) {
			return index;
		}
		index++;
	}
	return -1;
}



//flag
int find_contour_left_index(vector<contourFeature>& contour, int x, int y, int leftx, int lefty) {
	int index = 0;
	for (contourFeature& element : contour) {
		if (element.leftpoint.x == x && element.leftpoint.y == y) {
			element.leftpoint = cv::Point(leftx, lefty);
			return element.activecontourindex;
		}
		index++;
	}
	return -1;
}


//flag
int find_contour_right_index(vector<contourFeature>& contour, int x, int y, int rightx, int righty) {
	int index = 0;
	for (contourFeature& element : contour) {
		if (element.rightpoint.x == x && element.rightpoint.y == y) {
			element.rightpoint = cv::Point(rightx, righty);
			return element.activecontourindex;
		}
		index++;
	}
	return -1;
}

//flag
int find_contour_left_index(vector<contourFeature>& contour, int x, int y) {
	int index = 0;
	for (contourFeature& element : contour) {
		if (element.leftpoint.x == x && element.leftpoint.y == y) {
			return element.activecontourindex;
		}
		index++;
	}
	return -1;
}


//flag
int find_contour_right_index(vector<contourFeature>& contour, int x, int y) {
	int index = 0;
	for (contourFeature& element : contour) {
		if (element.rightpoint.x == x && element.rightpoint.y == y) {
			return element.activecontourindex;
		}
		index++;
	}
	return -1;
}



int find_contour(vector<cv::Point>& contour, vector<int>& contour_x, cv::Point point) {
	//【1】实现1
	int x = point.x;
	int y = point.y;
	int index = 0;
	//
	for (int&element : contour_x) {
		if (element == x) {
			if (contour[index].y == y) {
				return index;
			}
		}
		index++;
	}
	return -1;

}



////vector
int find_contour(vector<int>& contour_x, vector<int>& contour_y, cv::Point point) {

	int x = point.x;
	int y = point.y;
	//
	for (int i = 0; i < contour_x.size(); i++) {
		if (contour_x[i] == x) {
			if (contour_y[i] == y) {
				return i;
			}
		}
	}
	return -1;

}




int find_contour_back(vector<cv::Point>& contour, cv::Point point) {
	//【1】实现1
	int y = point.y;
	int x = point.x;
	for (int i = contour.size() - 1; i >= 0; i--) {
		if (contour[i].y == y) {
			if (contour[i].x == point.x) {
				return i;
			}
		}
	}

}



int find_int(vector<int>& vt, int t) {
	int index = 0;
	//
	for (const int &element : vt) {
		if (element == t) {
			return index;
		}
		index++;
	}
	return -1;
}



void find_int_erase(vector<contourFeature>& vt, int t) {
	int index = 0;
	//
	for (const contourFeature& element : vt) {
		if (element.activecontourindex == t) {
			vt.erase(vt.begin() + index);
			return;
		}
		index++;
	}
	return;
}




void find_int2(vector<contourFeature>& vt, int t1, int& index1, int t2, int& index2) {
	index1 = -1;
	index2 = -1;
	//
	bool flag1 = 1, flag2 = 1;
	int index = 0;
	for (const contourFeature& element : vt) {
		if (flag1 && element.activecontourindex == t1) {
			index1 = index;
			flag1 = 0;
		}
		if (flag2 && element.activecontourindex == t2) {
			index2 = index;
			flag2 = 0;
		}
		if (!flag1 && !flag2) {
			return;
		}
		index++;
	}
	return;
}



void find_int2_erase(vector<contourFeature>& vt, int t1, int leftx, int lefty, int t2, int& index2) {
	//
	bool flag1 = 1, flag2 = 1;
	int index = 0;
	for (contourFeature& element : vt) {
		if (flag1 && element.activecontourindex == t1) {
			element.leftpoint = cv::Point(leftx, lefty);
			flag1 = 0;
		}
		if (flag2 && element.activecontourindex == t2) {
			index2 = index;
			flag2 = 0;
		}
		if (!flag1 && !flag2) {
			return;
		}
		index++;
	}
	return;
}





void find_int2_erase(vector<contourFeature>& vt, int t1, int leftx, int lefty, int t2) {
	//
	bool flag1 = 1, flag2 = 1;
	int index = 0;
	int index2 = 0;
	for (contourFeature& element : vt) {
		if (flag1 && element.activecontourindex == t1) {
			element.leftpoint = cv::Point(leftx, lefty);
			flag1 = 0;
		}
		if (flag2 && element.activecontourindex == t2) {
			index2 = index;
			flag2 = 0;
		}
		if (!flag1 && !flag2) {
			vt.erase(vt.begin() + index2);
			return;
		}
		index++;
	}
	return;
}






void find_int2(vector<int>& vt, int t1, int&index1, int t2, int&index2) {
	index1 = -1;
	index2 = -1;
	//
	bool flag1 = 1, flag2 = 1;
	int index = 0;
	for (const int &element : vt) {
		if (flag1 && element == t1) {
			index1 = index;
			flag1 = 0;
		}
		if (flag2 && element == t2) {
			index2 = index;
			flag2 = 0;
		}
		if (!flag1 && !flag2) {
			return;
		}
		index++;
	}
	return;
}



void moments3(const vector<cv::Point>& points, double& m00, double& m10, double& m01) {
	m00 = 0.0;
	m10 = 0.0;
	m01 = 0.0;

	for (const cv::Point& p : points) {
		m00 += 1.0;            // 每个点的权重为1，等同于点的个数
		m10 += p.x;
		m01 += p.y;
	}
	return;
}




enum { CALIPERS_MAXHEIGHT = 0, CALIPERS_MINAREARECT = 1, CALIPERS_MAXDIST = 2 };
static void rotate90CCW(const cv::Point2f& in, cv::Point2f &out)
{
	out.x = -in.y;
	out.y = in.x;
}

static void rotate90CW(const cv::Point2f& in, cv::Point2f &out)
{
	out.x = in.y;
	out.y = -in.x;
}

static void rotate180(const cv::Point2f& in, cv::Point2f &out)
{
	out.x = -in.x;
	out.y = -in.y;
}

static bool firstVecIsRight(const cv::Point2f& vec1, const cv::Point2f &vec2)
{
	cv::Point2f tmp;
	rotate90CW(vec1, tmp);
	return tmp.x * vec2.x + tmp.y * vec2.y < 0;
}

static void rotatingCalipers(const cv::Point2f* points, int n, int mode, float* out)
{
	float minarea = FLT_MAX;
	float max_dist = 0;
	char buffer[32] = {};
	int i, k;
	cv::AutoBuffer<float> abuf(n * 3);
	float* inv_vect_length = abuf.data();
	cv::Point2f* vect = (cv::Point2f*)(inv_vect_length + n);
	int left = 0, bottom = 0, right = 0, top = 0;
	int seq[4] = { -1, -1, -1, -1 };
	cv::Point2f rot_vect[4];

	/* rotating calipers sides will always have coordinates
	 (a,b) (-b,a) (-a,-b) (b, -a)
	 */
	 /* this is a first base vector (a,b) initialized by (1,0) */
	float orientation = 0;
	float base_a;
	float base_b = 0;

	float left_x, right_x, top_y, bottom_y;
	cv::Point2f pt0 = points[0];

	left_x = right_x = pt0.x;
	top_y = bottom_y = pt0.y;

	for (i = 0; i < n; i++)
	{
		double dx, dy;

		if (pt0.x < left_x)
			left_x = pt0.x, left = i;

		if (pt0.x > right_x)
			right_x = pt0.x, right = i;

		if (pt0.y > top_y)
			top_y = pt0.y, top = i;

		if (pt0.y < bottom_y)
			bottom_y = pt0.y, bottom = i;

		cv::Point2f pt = points[(i + 1) & (i + 1 < n ? -1 : 0)];

		dx = pt.x - pt0.x;
		dy = pt.y - pt0.y;

		vect[i].x = (float)dx;
		vect[i].y = (float)dy;
		inv_vect_length[i] = (float)(1. / std::sqrt(dx*dx + dy * dy));

		pt0 = pt;
	}

	// find convex hull orientation
	{
		double ax = vect[n - 1].x;
		double ay = vect[n - 1].y;

		for (i = 0; i < n; i++)
		{
			double bx = vect[i].x;
			double by = vect[i].y;

			double convexity = ax * by - ay * bx;

			if (convexity != 0)
			{
				orientation = (convexity > 0) ? 1.f : (-1.f);
				break;
			}
			ax = bx;
			ay = by;
		}
		CV_Assert(orientation != 0);
	}
	base_a = orientation;

	/*****************************************************************************************/
	/*                         init calipers position                                        */
	seq[0] = bottom;
	seq[1] = right;
	seq[2] = top;
	seq[3] = left;
	/*****************************************************************************************/
	/*                         Main loop - evaluate angles and rotate calipers               */

	/* all of edges will be checked while rotating calipers by 90 degrees */
	for (k = 0; k < n; k++)
	{
		/* number of calipers edges, that has minimal angle with edge */
		int main_element = 0;

		/* choose minimum angle between calipers side and polygon edge by dot product sign */
		rot_vect[0] = vect[seq[0]];
		rotate90CW(vect[seq[1]], rot_vect[1]);
		rotate180(vect[seq[2]], rot_vect[2]);
		rotate90CCW(vect[seq[3]], rot_vect[3]);
		for (i = 1; i < 4; i++)
		{
			if (firstVecIsRight(rot_vect[i], rot_vect[main_element]))
				main_element = i;
		}

		/*rotate calipers*/
		{
			//get next base
			int pindex = seq[main_element];
			float lead_x = vect[pindex].x*inv_vect_length[pindex];
			float lead_y = vect[pindex].y*inv_vect_length[pindex];
			switch (main_element)
			{
			case 0:
				base_a = lead_x;
				base_b = lead_y;
				break;
			case 1:
				base_a = lead_y;
				base_b = -lead_x;
				break;
			case 2:
				base_a = -lead_x;
				base_b = -lead_y;
				break;
			case 3:
				base_a = -lead_y;
				base_b = lead_x;
				break;
			default:
				//CV_Error(CV_StsError, "main_element should be 0, 1, 2 or 3");
				break;
			}
		}
		/* change base point of main edge */
		seq[main_element] += 1;
		seq[main_element] = (seq[main_element] == n) ? 0 : seq[main_element];

		switch (mode)
		{
		case CALIPERS_MAXHEIGHT:
		{
			/* now main element lies on edge aligned to calipers side */

			/* find opposite element i.e. transform  */
			/* 0->2, 1->3, 2->0, 3->1                */
			int opposite_el = main_element ^ 2;

			float dx = points[seq[opposite_el]].x - points[seq[main_element]].x;
			float dy = points[seq[opposite_el]].y - points[seq[main_element]].y;
			float dist;

			if (main_element & 1)
				dist = (float)fabs(dx * base_a + dy * base_b);
			else
				dist = (float)fabs(dx * (-base_b) + dy * base_a);

			if (dist > max_dist)
				max_dist = dist;
		}
		break;
		case CALIPERS_MINAREARECT:
			/* find area of rectangle */
		{
			float height;
			float area;

			/* find vector left-right */
			float dx = points[seq[1]].x - points[seq[3]].x;
			float dy = points[seq[1]].y - points[seq[3]].y;

			/* dotproduct */
			float width = dx * base_a + dy * base_b;

			/* find vector left-right */
			dx = points[seq[2]].x - points[seq[0]].x;
			dy = points[seq[2]].y - points[seq[0]].y;

			/* dotproduct */
			height = -dx * base_b + dy * base_a;

			area = width * height;
			if (area <= minarea)
			{
				float *buf = (float *)buffer;

				minarea = area;
				/* leftist point */
				((int *)buf)[0] = seq[3];
				buf[1] = base_a;
				buf[2] = width;
				buf[3] = base_b;
				buf[4] = height;
				/* bottom point */
				((int *)buf)[5] = seq[0];
				buf[6] = area;
			}
		}
		break;
		}                       /*switch */
	}                           /* for */

	switch (mode)
	{
	case CALIPERS_MINAREARECT:
	{
		float *buf = (float *)buffer;

		float A1 = buf[1];
		float B1 = buf[3];

		float A2 = -buf[3];
		float B2 = buf[1];

		float C1 = A1 * points[((int *)buf)[0]].x + points[((int *)buf)[0]].y * B1;
		float C2 = A2 * points[((int *)buf)[5]].x + points[((int *)buf)[5]].y * B2;

		float idet = 1.f / (A1 * B2 - A2 * B1);

		float px = (C1 * B2 - C2 * B1) * idet;
		float py = (A1 * C2 - A2 * C1) * idet;

		out[0] = px;
		out[1] = py;

		out[2] = A1 * buf[2];
		out[3] = B1 * buf[2];

		out[4] = A2 * buf[4];
		out[5] = B2 * buf[4];
	}
	break;
	case CALIPERS_MAXHEIGHT:
	{
		out[0] = max_dist;
	}
	break;
	}
}

template<typename _Tp>
struct CHullCmpPoints
{
	bool operator()(const cv::Point_<_Tp>* p1, const cv::Point_<_Tp>* p2) const
	{
		if (p1->x != p2->x)
			return p1->x < p2->x;
		if (p1->y != p2->y)
			return p1->y < p2->y;
		return p1 < p2;
	}
};


template<typename _Tp, typename _DotTp>
static int Sklansky_(cv::Point_<_Tp>** array, int start, int end, int* stack, int nsign, int sign2)
{
	int incr = end > start ? 1 : -1;
	// prepare first triangle
	int pprev = start, pcur = pprev + incr, pnext = pcur + incr;
	int stacksize = 3;

	if (start == end ||
		(array[start]->x == array[end]->x &&
			array[start]->y == array[end]->y))
	{
		stack[0] = start;
		return 1;
	}

	stack[0] = pprev;
	stack[1] = pcur;
	stack[2] = pnext;

	end += incr; // make end = afterend

	while (pnext != end)
	{
		// check the angle p1,p2,p3
		_Tp cury = array[pcur]->y;
		_Tp nexty = array[pnext]->y;
		_Tp by = nexty - cury;

		if (CV_SIGN(by) != nsign)
		{
			_Tp ax = array[pcur]->x - array[pprev]->x;
			_Tp bx = array[pnext]->x - array[pcur]->x;
			_Tp ay = cury - array[pprev]->y;
			_DotTp convexity = (_DotTp)ay*bx - (_DotTp)ax*by; // if >0 then convex angle

			if (CV_SIGN(convexity) == sign2 && (ax != 0 || ay != 0))
			{
				pprev = pcur;
				pcur = pnext;
				pnext += incr;
				stack[stacksize] = pnext;
				stacksize++;
			}
			else
			{
				if (pprev == start)
				{
					pcur = pnext;
					stack[1] = pcur;
					pnext += incr;
					stack[2] = pnext;
				}
				else
				{
					stack[stacksize - 2] = pnext;
					pcur = pprev;
					pprev = stack[stacksize - 4];
					stacksize--;
				}
			}
		}
		else
		{
			pnext += incr;
			stack[stacksize - 1] = pnext;
		}
	}

	return --stacksize;
}





void convexHull_zy(cv::InputArray _points, cv::OutputArray _hull, bool clockwise, bool returnPoints)
{

	CV_Assert(_points.getObj() != _hull.getObj());
	cv::Mat points = _points.getMat();
	int i, total = points.checkVector(2), depth = points.depth(), nout = 0;
	int miny_ind = 0, maxy_ind = 0;
	CV_Assert(total >= 0 && (depth == CV_32F || depth == CV_32S));

	if (total == 0)
	{
		_hull.release();
		return;
	}

	returnPoints = !_hull.fixedType() ? returnPoints : _hull.type() != CV_32S;

	bool is_float = depth == CV_32F;
	cv::AutoBuffer<cv::Point*> _pointer(total);
	cv::AutoBuffer<int> _stack(total + 2), _hullbuf(total);
	cv::Point** pointer = _pointer.data();
	cv::Point2f** pointerf = (cv::Point2f**)pointer;
	cv::Point* data0 = points.ptr<cv::Point>();
	int* stack = _stack.data();
	int* hullbuf = _hullbuf.data();

	CV_Assert(points.isContinuous());

	for (i = 0; i < total; i++)
		pointer[i] = &data0[i];

	// sort the point set by x-coordinate, find min and max y
	if (!is_float)
	{
		std::sort(pointer, pointer + total, CHullCmpPoints<int>());
		for (i = 1; i < total; i++)
		{
			int y = pointer[i]->y;
			if (pointer[miny_ind]->y > y)
				miny_ind = i;
			if (pointer[maxy_ind]->y < y)
				maxy_ind = i;
		}
	}
	else
	{
		std::sort(pointerf, pointerf + total, CHullCmpPoints<float>());
		for (i = 1; i < total; i++)
		{
			float y = pointerf[i]->y;
			if (pointerf[miny_ind]->y > y)
				miny_ind = i;
			if (pointerf[maxy_ind]->y < y)
				maxy_ind = i;
		}
	}

	if (pointer[0]->x == pointer[total - 1]->x &&
		pointer[0]->y == pointer[total - 1]->y)
	{
		hullbuf[nout++] = 0;
	}
	else
	{
		// upper half
		int *tl_stack = stack;
		int tl_count = !is_float ?
			Sklansky_<int, int64>(pointer, 0, maxy_ind, tl_stack, -1, 1) :
			Sklansky_<float, double>(pointerf, 0, maxy_ind, tl_stack, -1, 1);
		int *tr_stack = stack + tl_count;
		int tr_count = !is_float ?
			Sklansky_<int, int64>(pointer, total - 1, maxy_ind, tr_stack, -1, -1) :
			Sklansky_<float, double>(pointerf, total - 1, maxy_ind, tr_stack, -1, -1);

		// gather upper part of convex hull to output
		if (!clockwise)
		{
			std::swap(tl_stack, tr_stack);
			std::swap(tl_count, tr_count);
		}

		for (i = 0; i < tl_count - 1; i++)
			hullbuf[nout++] = int(pointer[tl_stack[i]] - data0);
		for (i = tr_count - 1; i > 0; i--)
			hullbuf[nout++] = int(pointer[tr_stack[i]] - data0);
		int stop_idx = tr_count > 2 ? tr_stack[1] : tl_count > 2 ? tl_stack[tl_count - 2] : -1;

		// lower half
		int *bl_stack = stack;
		int bl_count = !is_float ?
			Sklansky_<int, int64>(pointer, 0, miny_ind, bl_stack, 1, -1) :
			Sklansky_<float, double>(pointerf, 0, miny_ind, bl_stack, 1, -1);
		int *br_stack = stack + bl_count;
		int br_count = !is_float ?
			Sklansky_<int, int64>(pointer, total - 1, miny_ind, br_stack, 1, 1) :
			Sklansky_<float, double>(pointerf, total - 1, miny_ind, br_stack, 1, 1);

		if (clockwise)
		{
			std::swap(bl_stack, br_stack);
			std::swap(bl_count, br_count);
		}

		if (stop_idx >= 0)
		{
			int check_idx = bl_count > 2 ? bl_stack[1] :
				bl_count + br_count > 2 ? br_stack[2 - bl_count] : -1;
			if (check_idx == stop_idx || (check_idx >= 0 &&
				pointer[check_idx]->x == pointer[stop_idx]->x &&
				pointer[check_idx]->y == pointer[stop_idx]->y))
			{
				// if all the points lie on the same line, then
				// the bottom part of the convex hull is the mirrored top part
				// (except the exteme points).
				bl_count = MIN(bl_count, 2);
				br_count = MIN(br_count, 2);
			}
		}

		for (i = 0; i < bl_count - 1; i++)
			hullbuf[nout++] = int(pointer[bl_stack[i]] - data0);
		for (i = br_count - 1; i > 0; i--)
			hullbuf[nout++] = int(pointer[br_stack[i]] - data0);

		// try to make the convex hull indices form
		// an ascending or descending sequence by the cyclic
		// shift of the output sequence.
		if (nout >= 3)
		{
			int min_idx = 0, max_idx = 0, lt = 0;
			for (i = 1; i < nout; i++)
			{
				int idx = hullbuf[i];
				lt += hullbuf[i - 1] < idx;
				if (lt > 1 && lt <= i - 2)
					break;
				if (idx < hullbuf[min_idx])
					min_idx = i;
				if (idx > hullbuf[max_idx])
					max_idx = i;
			}
			int mmdist = std::abs(max_idx - min_idx);
			if ((mmdist == 1 || mmdist == nout - 1) && (lt <= 1 || lt >= nout - 2))
			{
				int ascending = (max_idx + 1) % nout == min_idx;
				int i0 = ascending ? min_idx : max_idx, j = i0;
				if (i0 > 0)
				{
					for (i = 0; i < nout; i++)
					{
						int curr_idx = stack[i] = hullbuf[j];
						int next_j = j + 1 < nout ? j + 1 : 0;
						int next_idx = hullbuf[next_j];
						if (i < nout - 1 && (ascending != (curr_idx < next_idx)))
							break;
						j = next_j;
					}
					if (i == nout)
						memcpy(hullbuf, stack, nout * sizeof(hullbuf[0]));
				}
			}
		}
	}

	if (!returnPoints)
		cv::Mat(nout, 1, CV_32S, hullbuf).copyTo(_hull);
	else
	{
		_hull.create(nout, 1, CV_MAKETYPE(depth, 2));
		cv::Mat hull = _hull.getMat();
		size_t step = !hull.isContinuous() ? hull.step[0] : sizeof(cv::Point);
		for (i = 0; i < nout; i++)
			*(cv::Point*)(hull.ptr() + i * step) = data0[hullbuf[i]];
	}
}




cv::RotatedRect minAreaRect_zy(cv::InputArray _points)
{

	cv::Mat hull;
	cv::Point2f out[3];
	cv::RotatedRect box;

	convexHull_zy(_points, hull, false, true);

	if (hull.depth() != CV_32F)
	{
		cv::Mat temp;
		hull.convertTo(temp, CV_32F);
		hull = temp;
	}

	int n = hull.checkVector(2);
	const cv::Point2f* hpoints = hull.ptr<cv::Point2f>();

	if (n > 2)
	{
		rotatingCalipers(hpoints, n, CALIPERS_MINAREARECT, (float*)out);
		box.center.x = out[0].x + (out[1].x + out[2].x)*0.5f;
		box.center.y = out[0].y + (out[1].y + out[2].y)*0.5f;
		box.size.width = (float)std::sqrt((double)out[1].x*out[1].x + (double)out[1].y*out[1].y);
		box.size.height = (float)std::sqrt((double)out[2].x*out[2].x + (double)out[2].y*out[2].y);
		box.angle = (float)atan2((double)out[1].y, (double)out[1].x);
	}
	else if (n == 2)
	{
		box.center.x = (hpoints[0].x + hpoints[1].x)*0.5f;
		box.center.y = (hpoints[0].y + hpoints[1].y)*0.5f;
		double dx = hpoints[1].x - hpoints[0].x;
		double dy = hpoints[1].y - hpoints[0].y;
		box.size.width = (float)std::sqrt(dx*dx + dy * dy);
		box.size.height = 0;
		box.angle = (float)atan2(dy, dx);
	}
	else
	{
		if (n == 1)
			box.center = hpoints[0];
	}

	box.angle = (float)(box.angle * 180 / CV_PI);
	return box;
}






bool ifhavesameelement(vector<int>& v1, vector<int>& v2) {
	for (int i = 0; i < v1.size(); i++) {
		if (find(v2.begin(), v2.end(), v1[i]) != v2.end()) {
			return true;
		}
	}
	return false;
}


int maxelement(vector<int> v1) {
	if (v1.size() == 0) {
		return -1;
	}

	return v1[std::max_element(v1.begin(), v1.end()) - v1.begin()];

}



int minelement(vector<int> v1) {
	if (v1.size() == 0) {
		return -1;
	}
	return *std::min_element(v1.begin(), v1.end());
	//return v1[std::min_element(v1.begin(), v1.end()) - v1.begin()];

}




bool maxminelement(vector<int> v1, int& max, int& min) {
	if (v1.size() == 0) {
		return false;
	}
	//
	max = v1[0];
	min = v1[0];
	for (int i = 0; i < v1.size(); i++) {
		if (v1[i] > max) {
			max = v1[i];
		}
		if (v1[i] < min) {
			min = v1[i];
		}
	}
	return true;
}





bool countmaxmin_rownum(map<int, vector<int>> connectionsInput1, int& minrownum, int& maxrownum) {
	//[0]
	map<int, vector<int>>::iterator iter;

	//[1]异常处理
	if (connectionsInput1.size() == 0) {
		return false;
	}
	int flag = 0;
	for (iter = connectionsInput1.begin(); iter != connectionsInput1.end(); iter++) {
		if (iter->second.size() > 0) {
			flag = 1;
			//赋初值
			minrownum = iter->first;
			maxrownum = iter->first;
			break;
		}
	}
	if (flag == 0) {
		return false;
	}

	//[2]计算最小行号、最大行号、最小列号、最大列号
	for (iter = connectionsInput1.begin(); iter != connectionsInput1.end(); iter++) {
		if (iter->first > maxrownum) {
			maxrownum = iter->first;
		}
		if (iter->first < minrownum) {
			minrownum = iter->first;
		}
	}
	return true;

}

