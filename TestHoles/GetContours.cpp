#include "pch.h"
#include"Getcontours.h"
#include"blobassistfunctions.h"




//【1】从连通域中提取内外轮廓【传出vector<vector<vector<cv::Point>>>版本】
void  Getcontours::GetContoursByRegions(vector<Region> connections, vector<vector<vector<cv::Point>>>& contours, int AreaMin, int offset_x, int offset_y) {
	contours.clear();
	//
	for (int i = 0; i < connections.size(); i++) {
		if (connections[i].area<AreaMin) {
			continue;
		}
		else {
			vector<vector<cv::Point>> contour;
			this->GetContourByRegion(connections[i], contour, offset_x, offset_y);
			//
			contours.push_back(contour);
		}
	}
	return;
}


void Getcontours::GetContourByRegion(Region connections, vector<vector<cv::Point>>& contours, int offset_x, int offset_y) {
	//auto tm0 = insTime(0);

	/////////////【1.预处理】
	//[1]创建活动子轮廓数组           //定义一个用来遍历轮廓集合用的头指针
	std::vector<ContourSimple> ActiveContours;
	vector<cv::Point> LeftPoints, RightPoints;
	//
	std::vector<int> activecontournow;
	std::vector<int> ActiveContourIndexes;
	//临时变量
	int runstarttemp = 0;
	cv::Point start_thisrun, end_thisrun;
	int l_type, r_type;
	vector<int>::iterator vt_iter;
	int valuetemp, valuetemp1, valuetemp2;  //临时值
	int firstfather___start, lastfather_end;
	int start_now_sub1, end_now_add1;
	//
	int flag;


	/////////////【2.获取当前region的全部游程】
	std::vector<std::vector<RunLength>> runs(connections.col_informations.size());       //行数---该行的所有游程
	for (int i = 0; i < connections.col_informations.size(); i++) {
		for (int j = 0; j < connections.col_informations[i].size(); j += 2) {
			runs[i].push_back(RunLength(connections.col_informations[i][j], connections.col_informations[i][j + 1], connections.rowstart + i));
		}
	}

	//insInfo("GetContourByRegion1, %.3f ms", insTime2(&tm0));

	/////////////【3.分析上下两行之间的游程相互关系并生成轮廓】
	std::vector<RunLength> runs_lastrow = {};
	std::vector<RunLength> runs_thisrow = {};
	std::vector<RunLength> runs_nextrow = runs[0];
	int flagbreak = 0;
	//
	std::vector<int> index_intersectionwithlast;
	std::vector<int> index_intersectionwithnext;
	//
	std::vector<int> index_intersectionwithnext___now;
	std::vector<int> index_intersectionwithnext___last;

	//
	//【3.1】
	int start_now, end_now;
	int index_contour_left, index_contour_right;
	std::vector<ContourSimple>::iterator ActiveContours_temp, left, right;
	int DoneCount = 0;
	//
	for (int r = connections.rowstart; r <= connections.rowend; r++) {
		//【常用的临时变量抽取】
		int rownum_last = r - 1;
		int rownum_now = r;
		int rownum_next = r + 1;
		index_intersectionwithnext___last = index_intersectionwithnext___now;
		index_intersectionwithnext___now.resize(runs_nextrow.size() * 2);
		//【1】提取
		//上一行
		runs_lastrow = runs_thisrow;
		auto runs_lastrow_begin = runs_lastrow.begin();
		//本行
		runs_thisrow = runs_nextrow;
		//下一行
		runs_nextrow.clear();
		if (r + 1 >= connections.rowstart && r + 1 <= connections.rowend) {
			runs_nextrow = runs[r - connections.rowstart + 1];
		}
		auto runs_nextrow_begin = runs_nextrow.begin();


		//【2】遍历本行所有游程
		for (int i = 0; i < runs_thisrow.size(); i++) {
			//【2-0】【常用的临时变量抽取】
			start_now = runs_thisrow[i].start;
			end_now = runs_thisrow[i].end;
			start_thisrun.x = start_now;
			start_thisrun.y = rownum_now;
			end_thisrun.x = end_now;
			end_thisrun.y = rownum_now;
			//
			start_now_sub1 = start_now - 1;
			end_now_add1 = end_now + 1;


			//【2-1】找出上一行游程中与当前游程有交集的部分
			index_intersectionwithlast.clear();
			//[实现1]
			int j = -1;
			for (RunLength& element : runs_lastrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithlast.push_back(j);
				}
			}





			//[2]找出下一行与本行有交集的所有游程索引
			index_intersectionwithnext.clear();
			//[实现1]
			flagbreak = 0;
			j = -1;
			for (RunLength& element : runs_nextrow) {
				j++;
				if (element.end < start_now_sub1) {
					continue;
				}
				else if (end_now_add1 < element.start) {
					break;
				}
				else {
					index_intersectionwithnext.push_back(j);
					flagbreak = 1;
				}
			}
			if (flagbreak == 1) {
				index_intersectionwithnext___now[i * 2] = (index_intersectionwithnext.front());
				index_intersectionwithnext___now[i * 2 + 1] = (index_intersectionwithnext.back());   //index_intersectionwithnext.back()
			}
			else {
				index_intersectionwithnext___now[i * 2] = -1;
				index_intersectionwithnext___now[i * 2 + 1] = -1;
			}








			//[3]开始处理当前游程的轮廓关系

			//[3-1]无父子轮廓(当前游程与上一行无交集)
			if (index_intersectionwithlast.size() == 0) {
				//【!!!】无父子轮廓：当前行未在上一行中中找到与其连通的游程
					//【-------------------------------------------------创建外轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				 //[1]创建一对外轮廓
				ContourSimple contournew;
				contournew.ContourLeft.Size = 0;
				contournew.ContourLeft.insertBack__(end_thisrun);
				contournew.ContourLeft.insertBack(start_thisrun);
				contournew.IfActive = 1;
				contournew.type = 1;
				//
				if (ActiveContours.size() == 0) {
					contournew.IfMajor = 1;
				}
				else {
					contournew.IfMajor = 0;
				}
				//
				ActiveContourIndexes.push_back(ActiveContours.size());
				//
				LeftPoints.push_back(start_thisrun);    //尾
				RightPoints.push_back(end_thisrun);     //头
				//
				ActiveContours.push_back(contournew);
			}



			//[3-2]分叉联通
			if (index_intersectionwithnext.size() > 1) {
				//【!!!】分叉联通：父游程在子游程行中找到多个与其联通的游程
				//【-------------------------------------------------创建内轮廓------------------------------------------------】
				/*【子轮廓创建】*/
				for (int j = 0; j < index_intersectionwithnext.size() - 1; j++) {
					ContourSimple contournew;
					contournew.ContourLeft.Size = 0;
					contournew.ContourLeft.insertBack__(runs_nextrow[index_intersectionwithnext[j]].runEnd);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j]].end + 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].start - 1, rownum_now);
					contournew.ContourLeft.insertBack(runs_nextrow[index_intersectionwithnext[j + 1]].runStart);
					//
					contournew.IfActive = 1;
					contournew.type = 0;               //定义为内轮廓
					contournew.IfMajor = 0;
					//
					ActiveContourIndexes.push_back(ActiveContours.size());
					//
					LeftPoints.push_back(contournew.ContourLeft.tail->data);    //尾
					RightPoints.push_back(contournew.ContourLeft.head->data);  //头
					//
					ActiveContours.push_back(contournew);
				}
			}





			//[3-3]初始连通（当前游程第一个交集的上一行游程，也与本游程第一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast[0];
				if (index_intersectionwithnext___last[valuetemp2 * 2] == i) {
					valuetemp = find_contour(LeftPoints, runs_lastrow[valuetemp2].runStart);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					firstfather___start = runs_lastrow[valuetemp2].start;
					//
					if (firstfather___start - start_now >= 2) {
						////判断firstfather___start - 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_thisrow.size();ind_n++) {
						//	if (runs_thisrow[ind_n].start<= firstfather___start - 1 && runs_thisrow[ind_n].end >= firstfather___start - 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertBack(firstfather___start - 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else if (firstfather___start - start_now <= -2) {
						////判断firstfather___start + 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_lastrow.size(); ind_n++) {
						//	if (runs_lastrow[ind_n].start <= start_now-1 && runs_lastrow[ind_n].end >= start_now - 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now-1);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_now - 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertBack(start_thisrun);
					}
					//
					LeftPoints[valuetemp] = start_thisrun;
				}
			}



			//[3-4]交汇连通（当前游程与上一行有多个交集）
			if (index_intersectionwithlast.size() > 1) {
				//【!!!】交汇连通：当前行在上一行行中找到多个与其连通的游程
				//当前数组下可能存在多组交汇连通
				for (int a = 0; a < index_intersectionwithlast.size() - 1; a++) {
					/*【子轮廓联结】*/
					//[1]计算父游程1和父游程2

					//[2]找到当前交汇连通对应的左轮廓和右轮廓
					index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, runs_lastrow[index_intersectionwithlast[a + 1]].runStart)];
					ActiveContours[index_contour_left].ContourLeft.insertBack(runs_lastrow[index_intersectionwithlast[a + 1]].start - 1, rownum_now);

					index_contour_right = ActiveContourIndexes[find_contour(RightPoints, runs_lastrow[index_intersectionwithlast[a]].runEnd)];
					ActiveContours[index_contour_right].ContourLeft.insertFront(runs_lastrow[index_intersectionwithlast[a]].end + 1, rownum_now);


					//[3]分析指向关系
					if (index_contour_left == index_contour_right) {
						//互相指向
						//【------------------------------------------------内轮廓完结------------------------------------------------】
						left = ActiveContours.begin() + index_contour_left;
						left->IfActive = 0;
						left->type = 0;
						//
						DoneCount++;
						//
						valuetemp = find_int(ActiveContourIndexes, index_contour_left);
						if (valuetemp != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp);
							RightPoints.erase(RightPoints.begin() + valuetemp);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
						}
					}
					else {
						//【-------------------------------------------------轮廓连接合并------------------------------------------------】
						//不互相指向
						//[0]
						left = ActiveContours.begin() + index_contour_left;
						right = ActiveContours.begin() + index_contour_right;
						//[1]处理轮廓点集
						left->ContourLeft.insertBack(right->ContourLeft);
						right->ContourLeft.head = nullptr;
						//[3]
						right->IfActive = -1;
						//
						left->IfMajor = (left->IfMajor || right->IfMajor);
						//
						find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
						//
						LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
						//
						if (valuetemp1 != -1) {
							LeftPoints.erase(LeftPoints.begin() + valuetemp1);
							RightPoints.erase(RightPoints.begin() + valuetemp1);
							ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);

						}

					}
				}

			}


			//[3-5]终止连通（当前游程最后一个交集的上一行游程，也与本游程最后一个交集）
			if (index_intersectionwithlast.size() >= 1) {
				valuetemp2 = index_intersectionwithlast.back();
				if (index_intersectionwithnext___last[valuetemp2 * 2 + 1] == i) {
					valuetemp = find_contour(RightPoints, runs_lastrow[valuetemp2].runEnd);
					int valuetemp_1 = ActiveContourIndexes[valuetemp];
					//
					lastfather_end = runs_lastrow[valuetemp2].end;   //当前游程的最后一个父游程
					if (lastfather_end - end_now >= 2) {
						////判断lastfather_end - 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_lastrow.size(); ind_n++) {
						//	if (runs_lastrow[ind_n].start <= end_now + 1 && runs_lastrow[ind_n].end >= end_now + 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now-1);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_now + 1, rownum_now - 1);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else if (lastfather_end - end_now <= -2) {
						////判断lastfather_end + 1, rownum_now点在不在连通域上，如果是加入轮廓中
						//for (int ind_n = 0; ind_n < runs_thisrow.size(); ind_n++) {
						//	if (runs_thisrow[ind_n].start <= lastfather_end + 1 && runs_thisrow[ind_n].end >= lastfather_end + 1) {
						//		ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						//		break;
						//	}
						//}
						ActiveContours[valuetemp_1].ContourLeft.insertFront(lastfather_end + 1, rownum_now);
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);
					}
					else {
						ActiveContours[valuetemp_1].ContourLeft.insertFront(end_thisrun);

					}
					//
					RightPoints[valuetemp] = end_thisrun;
				}

			}




			//[3-6]无子父轮廓（当前游程与下一行游程无交集）
			if (index_intersectionwithnext.size() == 0) {
				/*【子轮廓联结】*/

				//[2]找到p_left和p_right对应的轮廓索引
				index_contour_left = ActiveContourIndexes[find_contour(LeftPoints, start_thisrun)];
				index_contour_right = ActiveContourIndexes[find_contour(RightPoints, end_thisrun)];


				//[3]分析指向关系
				if (index_contour_left == index_contour_right) {
					//互相指向
					//【-------------------------------------------------外轮廓完结------------------------------------------------】
					left = ActiveContours.begin() + index_contour_left;
					left->IfActive = 0;
					left->type = 1;
					//
					DoneCount++;
					//
					valuetemp = find_int(ActiveContourIndexes, index_contour_left);
					if (valuetemp != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp);
						RightPoints.erase(RightPoints.begin() + valuetemp);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp);
					}
				}
				else {
					//【-------------------------------------------------轮廓连接合并------------------------------------------------】
					//不互相指向(将右轮廓并入左轮廓)
					left = ActiveContours.begin() + index_contour_left;
					right = ActiveContours.begin() + index_contour_right;
					//[1]处理轮廓
					left->ContourLeft.insertBack(right->ContourLeft);
					right->ContourLeft.head = nullptr;
					//[3]
					right->IfActive = -1;
					//
					left->IfMajor = (left->IfMajor || right->IfMajor);
					//right->clear();
					//更新轮廓端点列表index_contour_right
					find_int2(ActiveContourIndexes, index_contour_left, valuetemp, index_contour_right, valuetemp1);
					LeftPoints[valuetemp] = (left->ContourLeft.tail->data);
					//index_contour_left从活动轮廓索引中去除
					if (valuetemp1 != -1) {
						LeftPoints.erase(LeftPoints.begin() + valuetemp1);
						RightPoints.erase(RightPoints.begin() + valuetemp1);
						ActiveContourIndexes.erase(ActiveContourIndexes.begin() + valuetemp1);
					}

				}

			}
		}

	}



	//insInfo("GetContourByRegion2, %.3f ms", insTime2(&tm0));



	cv::Point offset = cv::Point(offset_x, offset_y);
	/////////////【4.整理最终的轮廓结果】
	contours = vector<vector<cv::Point>>(DoneCount);
	//
	int b;
	int j;
	int indexson = 1;
	//
	for (ContourSimple&element : ActiveContours) {
		valuetemp++;
		//[2-1]
		if (element.IfActive != 0) {
			element.ContourLeft.releaseContoursLinkedList();
			continue;
		}
		//[2-2]
		if (element.IfMajor == 1) {   //element.IfMajor==1
			//[4.1]当前轮廓作为连通域的外轮廓，放在contours[0]
			b = element.ContourLeft.Size;
			contours[0].resize(b);
			j = 0;
			while (element.ContourLeft.head) {
				contours[0][j] = element.ContourLeft.head->data + offset;
				//
				Nodecontour* temp = element.ContourLeft.head;
				element.ContourLeft.head = temp->next;
				element.ContourLeft.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
			if (contours[0].size() > 1 && contours[0].back() == contours[0].front()) {
				contours[0].pop_back();
			}
		}
		else {
			//[4.2]当前轮廓作为连通域的内轮廓
			b = element.ContourLeft.Size;
			contours[indexson].resize(b);
			j = 0;
			while (element.ContourLeft.head) {
				contours[indexson][j] = element.ContourLeft.head->data + offset;
				//
				Nodecontour* temp = element.ContourLeft.head;
				element.ContourLeft.head = temp->next;
				element.ContourLeft.Size--;
				if (temp->prev) {
					temp->prev = nullptr;
				}
				delete temp;
				temp = nullptr;
				j++;
			}
			if (contours[indexson].size() > 1 && contours[indexson].back() == contours[indexson].front()) {
				contours[indexson].pop_back();
			}
			indexson++;
		}
		
	}


	//insInfo("GetContourByRegion3, %.3f ms", insTime2(&tm0));

	return;
}



bool Getcontours::union1(const vector<Region> connectionsInput, Region& connectionOutput) {

	//[0]计算connectionsInput中出现的最大行号
	int rowmax = INT_MIN;
	int rowmin = INT_MAX;
	for (const Region&element : connectionsInput) {
		if (element.rowend > rowmax) {
			rowmax = element.rowend;
		}
		if (element.rowstart < rowmin) {
			rowmin = element.rowstart;
		}
	}



	//[1]统计connectionsInput中所有出现过的行号对应的connectionsInput索引
	vector<vector<int>> rownums_all(rowmax + 1);       //一个行号对应-->包含当前行号元素的connectionsInput索引号
	for (int i = 0; i < connectionsInput.size(); i++) {
		for (int r = connectionsInput[i].rowstart; r <= connectionsInput[i].rowend; r++) {
			rownums_all[r].push_back(i);
		}
	}


	//insInfo("union1-1, %.3f ms", insTime2(&tm0));


	//[2]处理每一行数据,把参与合并的所有连通域在本行内0、1信息汇总
	connectionOutput.area = 0;
	connectionOutput.col_informations.clear();
	connectionOutput.rowstart = rowmin;
	connectionOutput.rowend = rowmax;
	//
	vector<bool>::iterator it;
	vector<int>* vn = nullptr;
	//
	for (int r = rowmin; r <= rowmax; r++) {
		//[2-1]空白行处理
		vn = &rownums_all[r];
		if (vn->size() == 0) {
			connectionOutput.col_informations.push_back({});
			continue;
		}



		//[2-2]计算当前行最大的列号和
		int maxcol = INT_MIN;
		int maxtemp;
		int mincol = INT_MAX;
		int mintemp;
		for (int j = 0; j < vn->size(); j++) {
			maxminelement(connectionsInput[(*vn)[j]].col_informations[r - connectionsInput[(*vn)[j]].rowstart], maxtemp, mintemp);
			maxcol = max(maxtemp, maxcol);
			mincol = min(mintemp, mincol);
		}



		//[2-3]统计当前行0、1分布
		vector<bool> elements(maxcol - mincol + 1, false);
		it = elements.begin();
		//
		for (int j = 0; j < vn->size(); j++) {
			//connectionsInput[j]中在本行中有run
			const vector<int>& colnums = connectionsInput[(*vn)[j]].col_informations[r - connectionsInput[(*vn)[j]].rowstart];
			for (int m = 0; m < colnums.size(); m += 2) {
				////[实现1]
				std::fill(it + colnums[m] - mincol, it + colnums[m + 1] - mincol + 1, 1);

				////[实现2]
				//std::transform(it + colnums[m] - mincol, it + colnums[m + 1] - mincol + 1, it + colnums[m] - mincol, [](int value) {
				//	return true; 
				//});

				////[实现3]
				//std::replace_if(it + colnums[m] - mincol, it + colnums[m + 1] - mincol + 1, predicate, true);
			}
		}



		//[2-4]整理当前行的游程情况
		vector<int> runnow;
		if (elements[0] == 1) {
			runnow.push_back(mincol);
		}
		for (int j = 0; j < maxcol - mincol; j++) {
			if (elements[j] == 0 && elements[j + 1] == 1) {
				runnow.push_back(j + mincol + 1);
				continue;
			}
			if (elements[j] == 1 && elements[j + 1] == 0) {
				connectionOutput.area += (j + mincol - runnow.back() + 1);
				runnow.push_back(j + mincol);
				continue;
			}
		}
		if (elements[maxcol - mincol] == 1) {
			connectionOutput.area += (maxcol + mincol - runnow.back() + 1);
			runnow.push_back(maxcol);
		}
		//
		connectionOutput.col_informations.push_back(runnow);
	}
	//
	//insInfo("union1-2, %.3f ms", insTime2(&tm0));
	return true;

}



bool Getcontours::connection(Region connectionInput, vector<Region>& connections) {

	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
	//中间变量
	vector<int> labelsintersection;
	int runstarttemp_1 = 0;   //runstarttemp-1
	int runendtemp_1 = 0;   //runendtemp+1
	vector<Run> thisrow_indexruns;
	vector<Run> lastrow_indexruns;
	//
	vector<int>::iterator it_temp;
	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
	int i;
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r - connectionInput.rowstart].size(); j += 2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
			runendtemp_1 = runendtemp + 1;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
					break;
				}
				else {
					labelsintersection.push_back(elementrun->label);
					if (valuetemp == 0) {
						last_start_intersection = i;
						runlabeltemp = elementrun->label;
						valuetemp++;
					}
				}
			}
			//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
			if (valuetemp == 0) {
				runlabeltemp = label;
				label++;
			}
			else {
				/*runlabeltemp = labelsintersection[0];*/
				if (labelsintersection.size() > 1) {
					//去重
					std::sort(labelsintersection.begin(), labelsintersection.end());
					it_temp = unique(labelsintersection.begin(), labelsintersection.end());
					if (it_temp != labelsintersection.end()) {
						labelsintersection.erase(it_temp, labelsintersection.end());
						//
						if (labelsintersection.size() > 1) {
							minindex_vector.push_back(labelsintersection[0]);
							label_equals.push_back(labelsintersection);
						}
					}
					else {
						minindex_vector.push_back(labelsintersection[0]);
						label_equals.push_back(labelsintersection);
					}

				}
			}


			//3.
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r] = (thisrow_indexruns);
	}







	//insInfo("timeINS_1：获取游程信息, %.3f ms", insTime2(&tm0));



	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as(minindex_vector);
	int index_temp = 0;
	for (int&element : sort_minindex_vector) {
		for (int&element1 : label_equals[element]) {
			labelsbelongs[element1].push_back(index_temp);
		}
		index_temp++;
	}


	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));

	//【2】
	//labeltoconnection为本步要输出的label的查找表
	vector<int> map_LabelsInResults(label, -1);
	int count = 0;
	vector<int> Add_labelsbelongs;
	vector<int> Do_labelsbelongs;
	//
	for (int i = 0; i < labelsbelongs.size(); i++) {
		if (labeltoconnection[i] != i) {
			continue;
		}
		map_LabelsInResults[i] = count;
		count++;
		//
		Do_labelsbelongs = { i };
		while (1) {
			Add_labelsbelongs.clear();
			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
					for (int& p : label_equals[sort_minindex_vector[k]]) {
						if (labeltoconnection[p] != i) {
							labeltoconnection[p] = i;
							Add_labelsbelongs.push_back(p);
						}

					}
				}
			}
			if (Add_labelsbelongs.size() == 0) {
				break;
			}
			else {
				Do_labelsbelongs = Add_labelsbelongs;
			}
		}
	}



	//insInfo("timeINS_2_2:梳理等价对, %.3f ms", insTime2(&tm0));





	//【3.获取每个连通域包含的游程】
	connections.clear();
	connections.resize(count);
	Region* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			if (r > element->rowend) {
				element->rowend = r;
				element->col_informations.insert(element->col_informations.end(), { elementRun.start ,elementRun.end });
				if (element->rowstart == -1) {
					element->rowstart = r;
				}
				element->area += (elementRun.end - elementRun.start + 1);
			}
			else {
				element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start,elementRun.end });

				//element->col_informations.back().push_back(elementRun.start);
				//element->col_informations.back().push_back(elementRun.end);
				element->area += (elementRun.end - elementRun.start + 1);
			}
		}
		r++;
	}





	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}




bool Getcontours::connection(const vector<Region> connectionInputs, vector<Region>& connections) {
	connections.clear();
	if (connectionInputs.size() == 0) {
		return true;
	}

	//
	Region connectionInput;
	this->union1(connectionInputs, connectionInput);



	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                            //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
	//中间变量
	vector<int> labelsintersection;
	int runstarttemp_1 = 0;   //runstarttemp-1
	int runendtemp_1 = 0;   //runendtemp+1
	vector<Run> thisrow_indexruns;
	vector<Run> lastrow_indexruns;
	//
	vector<int>::iterator it_temp;
	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
	int i;
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r - connectionInput.rowstart].size(); j += 2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp - 1;   //runstarttemp-1
			runendtemp_1 = runendtemp + 1;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
					break;
				}
				else {
					labelsintersection.push_back(elementrun->label);
					if (valuetemp == 0) {
						last_start_intersection = i;
						runlabeltemp = elementrun->label;
						valuetemp++;
					}
				}
			}
			//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
			if (valuetemp == 0) {
				runlabeltemp = label;
				label++;
			}
			else {
				/*runlabeltemp = labelsintersection[0];*/
				if (labelsintersection.size() > 1) {
					//去重
					std::sort(labelsintersection.begin(), labelsintersection.end());
					it_temp = unique(labelsintersection.begin(), labelsintersection.end());
					if (it_temp != labelsintersection.end()) {
						labelsintersection.erase(it_temp, labelsintersection.end());
						//
						if (labelsintersection.size() > 1) {
							minindex_vector.push_back(labelsintersection[0]);
							label_equals.push_back(labelsintersection);
						}
					}
					else {
						minindex_vector.push_back(labelsintersection[0]);
						label_equals.push_back(labelsintersection);
					}

				}
			}


			//3.
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r] = (thisrow_indexruns);
	}







	//insInfo("timeINS_1：获取游程信息, %.3f ms", insTime2(&tm0));



	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as(minindex_vector);
	int index_temp = 0;
	for (int&element : sort_minindex_vector) {
		for (int&element1 : label_equals[element]) {
			labelsbelongs[element1].push_back(index_temp);
		}
		index_temp++;
	}


	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));

	//【2】
	//labeltoconnection为本步要输出的label的查找表
	vector<int> map_LabelsInResults(label, -1);
	int count = 0;
	vector<int> Add_labelsbelongs;
	vector<int> Do_labelsbelongs;
	//
	for (int i = 0; i < labelsbelongs.size(); i++) {
		if (labeltoconnection[i] != i) {
			continue;
		}
		map_LabelsInResults[i] = count;
		count++;
		//
		Do_labelsbelongs = { i };
		while (1) {
			Add_labelsbelongs.clear();
			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
					for (int& p : label_equals[sort_minindex_vector[k]]) {
						if (labeltoconnection[p] != i) {
							labeltoconnection[p] = i;
							Add_labelsbelongs.push_back(p);
						}

					}
				}
			}
			if (Add_labelsbelongs.size() == 0) {
				break;
			}
			else {
				Do_labelsbelongs = Add_labelsbelongs;
			}
		}
	}



	//insInfo("timeINS_2_2:梳理等价对, %.3f ms", insTime2(&tm0));





	//【3.获取每个连通域包含的游程】
	connections.clear();
	connections.resize(count);
	Region* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			if (r > element->rowend) {
				element->rowend = r;
				element->col_informations.insert(element->col_informations.end(), { elementRun.start ,elementRun.end });
				if (element->rowstart == -1) {
					element->rowstart = r;
				}
				element->area += (elementRun.end - elementRun.start + 1);
			}
			else {
				element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start,elementRun.end });

				//element->col_informations.back().push_back(elementRun.start);
				//element->col_informations.back().push_back(elementRun.end);
				element->area += (elementRun.end - elementRun.start + 1);
			}
		}
		r++;
	}





	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}




bool Getcontours::connection_4(Region connectionInput, vector<Region>& connections) {

	//【1.游程编码的第一次全图遍历,生成储存第一次全图遍历结果的容器】
	vector<vector<Run>> runs(connectionInput.rowend + 1);
	//runs.reserve(connectionInput.rowend+1);                          //图像上所有游程的集合
	vector<vector<int>> label_equals;           //label等价对
	//
	int label = 0;
	//
	int runstarttemp = 0;
	int runendtemp = 0;
	int runlabeltemp = 0;
	//
	int r, c;
	//中间变量
	vector<int> labelsintersection;
	int runstarttemp_1 = 0;   //runstarttemp-1
	int runendtemp_1 = 0;   //runendtemp+1
	vector<Run> thisrow_indexruns;
	vector<Run> lastrow_indexruns;
	//
	vector<int>::iterator it_temp;
	vector<int>::iterator it_lastrow_indexruns_ends_begin, it_lastrow_indexruns_ends_end;
	int i;
	int valuetemp;
	int last_start_intersection;   //上一个游程第一个有交集的上一行游程索引
	int lastrow_indexruns_size;
	const Run* elementrun = nullptr;
	//
	vector<int> minindex_vector;


	for (int r = connectionInput.rowstart; r <= connectionInput.rowend; r++) {
		lastrow_indexruns = thisrow_indexruns;
		lastrow_indexruns_size = lastrow_indexruns.size();
		//
		thisrow_indexruns.clear();   //本行内的run
		last_start_intersection = 0;   //上一个游程第一个有交集的上一行游程索引
		//
		for (int j = 0; j < connectionInput.col_informations[r - connectionInput.rowstart].size(); j += 2) {
			runstarttemp = connectionInput.col_informations[r - connectionInput.rowstart][j];
			runendtemp = connectionInput.col_informations[r - connectionInput.rowstart][j + 1];
			//
			runstarttemp_1 = runstarttemp;   //runstarttemp-1
			runendtemp_1 = runendtemp;     //runendtemp+1
			//计算当前run的label
			//遍历上一行的所有run，找出与当前run有重叠的所有run的编号
			labelsintersection.clear();
			//
			valuetemp = 0;
			for (i = last_start_intersection; i < lastrow_indexruns_size; i++) {
				elementrun = &lastrow_indexruns[i];
				if (elementrun->end < runstarttemp_1) {
					continue;
				}
				else if (runendtemp_1 < elementrun->start) {     //runendtemp_1
					break;
				}
				else {
					labelsintersection.push_back(elementrun->label);
					if (valuetemp == 0) {
						last_start_intersection = i;
						runlabeltemp = elementrun->label;
						valuetemp++;
					}
				}
			}
			//2.如果当前run和上一行多个run存在重叠，则保存上一行的runlabel为等价对
			if (valuetemp == 0) {
				runlabeltemp = label;
				label++;
			}
			else {
				/*runlabeltemp = labelsintersection[0];*/
				if (labelsintersection.size() > 1) {
					//去重
					std::sort(labelsintersection.begin(), labelsintersection.end());
					it_temp = unique(labelsintersection.begin(), labelsintersection.end());
					if (it_temp != labelsintersection.end()) {
						labelsintersection.erase(it_temp, labelsintersection.end());
						//
						if (labelsintersection.size() > 1) {
							minindex_vector.push_back(labelsintersection[0]);
							label_equals.push_back(labelsintersection);
						}
					}
					else {
						minindex_vector.push_back(labelsintersection[0]);
						label_equals.push_back(labelsintersection);
					}

				}
			}


			//3.
			thisrow_indexruns.push_back(Run(runstarttemp, runendtemp, r, runlabeltemp));
		}
		runs[r] = (thisrow_indexruns);
	}







	//insInfo("timeINS_1：获取游程信息, %.3f ms", insTime2(&tm0));



	//【2.梳理等价对】
	//【1】
	//[1]数据初始化
	vector<vector<int>> labelsbelongs(label);
	vector<int> labeltoconnection(label);
	std::iota(labeltoconnection.begin(), labeltoconnection.end(), 0);

	//[2]
	//将等价对按照最小label从小到大排序（存入label_equals_sort）
	//遍历获得每个label都属于哪个等价对(存入labelsbelongs)
	vector<int> sort_minindex_vector = sort_indexes_as(minindex_vector);
	int index_temp = 0;
	for (int&element : sort_minindex_vector) {
		for (int&element1 : label_equals[element]) {
			labelsbelongs[element1].push_back(index_temp);
		}
		index_temp++;
	}


	//insInfo("timeINS_2_1:梳理等价对, %.3f ms", insTime2(&tm0));

	//【2】
	//labeltoconnection为本步要输出的label的查找表
	vector<int> map_LabelsInResults(label, -1);
	int count = 0;
	vector<int> Add_labelsbelongs;
	vector<int> Do_labelsbelongs;
	//
	for (int i = 0; i < labelsbelongs.size(); i++) {
		if (labeltoconnection[i] != i) {
			continue;
		}
		map_LabelsInResults[i] = count;
		count++;
		//
		Do_labelsbelongs = { i };
		while (1) {
			Add_labelsbelongs.clear();
			for (int j = 0; j < Do_labelsbelongs.size(); j++) {
				for (int& k : labelsbelongs[Do_labelsbelongs[j]]) {
					for (int& p : label_equals[sort_minindex_vector[k]]) {
						if (labeltoconnection[p] != i) {
							labeltoconnection[p] = i;
							Add_labelsbelongs.push_back(p);
						}

					}
				}
			}
			if (Add_labelsbelongs.size() == 0) {
				break;
			}
			else {
				Do_labelsbelongs = Add_labelsbelongs;
			}
		}
	}



	//insInfo("timeINS_2_2:梳理等价对, %.3f ms", insTime2(&tm0));





	//【3.获取每个连通域包含的游程】
	connections.clear();
	connections.resize(count);
	Region* element = nullptr;
	r = 0;
	for (const vector<Run>& elementRuns : runs) {
		for (const Run& elementRun : elementRuns) {
			element = &connections[map_LabelsInResults[labeltoconnection[elementRun.label]]];
			if (r > element->rowend) {
				element->rowend = r;
				element->col_informations.insert(element->col_informations.end(), { elementRun.start ,elementRun.end });
				if (element->rowstart == -1) {
					element->rowstart = r;
				}
				element->area += (elementRun.end - elementRun.start + 1);
			}
			else {
				element->col_informations.back().insert(element->col_informations.back().end(), { elementRun.start,elementRun.end });

				//element->col_informations.back().push_back(elementRun.start);
				//element->col_informations.back().push_back(elementRun.end);
				element->area += (elementRun.end - elementRun.start + 1);
			}
		}
		r++;
	}





	//insInfo("timeINS:connection耗时, %.3f ms", insTime2(&tm0));
	return true;
}



bool Getcontours::union2(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = connectionsInput1;
	connectionsInput.insert(connectionsInput.end(), connectionsInput2.begin(), connectionsInput2.end());
	//
	return this->union1(connectionsInput, connectionOutput);
}



bool Getcontours::union2(const Region connectionsInput1, const vector<Region> connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = connectionsInput2;
	connectionsInput.push_back(connectionsInput1);
	//
	return this->union1(connectionsInput, connectionOutput);
}


bool Getcontours::union2(const vector<Region> connectionsInput1, const Region connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = connectionsInput1;
	connectionsInput.push_back(connectionsInput2);
	//
	return this->union1(connectionsInput, connectionOutput);
}


bool Getcontours::union2(const Region connectionsInput1, const Region connectionsInput2, Region& connectionOutput) {
	vector<Region>  connectionsInput = { connectionsInput1 ,connectionsInput2 };
	//
	return this->union1(connectionsInput, connectionOutput);
}


cv::Rect Getcontours::countimageboundingbox(Region region) {
	if (region.col_informations.size() == 0) {
		cv::Rect(-1, -1, 0, 0);
	}
	int xmin = INT_MAX;
	int xmax = INT_MIN;
	for (vector<int>& element : region.col_informations) {
		if (element.size() > 0) {
			if (element.front() < xmin) {
				xmin = element.front();
			}
			if (element.back() > xmax) {
				xmax = element.back();
			}
		}

	}
	//
	return cv::Rect(xmin, region.rowstart, xmax - xmin + 1, region.rowend - region.rowstart + 1);
}
bool Getcontours::countmaxmin_rownum_colnum(Region connectionsInput1, int& minrownum, int& maxrownum, int& mincolnum, int& maxcolnum) {
	cv::Rect rect = this->countimageboundingbox(connectionsInput1);
	minrownum = rect.y;
	maxrownum = rect.y + rect.height;
	mincolnum = rect.x;
	maxcolnum = rect.x + rect.width;
	return true;

}



bool Getcontours::getholes(const vector<Region> connectionsInput1, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();

	//[1]Union
	Region connectionsInput1_union1;
	this->union1(connectionsInput1, connectionsInput1_union1);
	//小于3行的blob不会存在孔洞
	if (connectionsInput1_union1.area < 3) {
		return true;
	}
	//insInfo("timeholes-0, %.3f ms", insTime2(&tm0));


	//[2]计算当前union后区域的最大行号、最小行号、最大列号、最小列号
	int minrownum, maxrownum, mincolnum, maxcolnum;
	if (this->countmaxmin_rownum_colnum(connectionsInput1_union1, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
		return true;
	}
	//insInfo("timeholes-1, %.3f ms", insTime2(&tm0));


	//[3]提取当前的子连通域的最小外接矩形中的所有空隙
	Region connectionInside;
	connectionInside.rowstart = -1;
	connectionInside.rowend = -1;
	for (int r = connectionsInput1_union1.rowstart; r <= connectionsInput1_union1.rowend; r++) {
		vector<int>& thiscolnums = connectionsInput1_union1.col_informations[r - connectionsInput1_union1.rowstart];
		//
		if (thiscolnums.size() < 1) {
			if (connectionInside.rowstart == -1) {
				connectionInside.rowstart = r;
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			else {
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			continue;
		}
		vector<int> colholes;
		//[2-1]
		if (thiscolnums[0] > mincolnum) {
			colholes.push_back(mincolnum);
			colholes.push_back(thiscolnums[0] - 1);
		}
		//[2-2]
		for (int j = 1; j < thiscolnums.size() - 1; j += 2) {
			colholes.push_back(thiscolnums[j] + 1);
			colholes.push_back(thiscolnums[j + 1] - 1);
		}
		//[2-3]
		if (thiscolnums[thiscolnums.size() - 1] < maxcolnum) {
			colholes.push_back(thiscolnums[thiscolnums.size() - 1] + 1);
			colholes.push_back(maxcolnum);
		}
		//
		if (connectionInside.rowstart == -1) {
			connectionInside.rowstart = r;
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
		else {
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
	}

	//insInfo("timeholes-2, %.3f ms", insTime2(&tm0));


	//[4]筛选空隙中的孔洞
	vector <Region> connectionHolestemp;
	this->connection_4(connectionInside, connectionHolestemp);

	//insInfo("timeholes-3, %.3f ms", insTime2(&tm0));
	vector<Region> connectionOutput1;
	for (int j = 0; j < connectionHolestemp.size(); j++) {
		//[3-1]如果connectionsInput1[i]的最小行号和最大行号包含在内，则不是孔洞
		if (connectionHolestemp[j].rowstart == minrownum ||
			connectionHolestemp[j].rowend == maxrownum) {
			continue;
		}
		//[3-2]如果connectionsInput1[i]的最小列号和最大列号包含在内，则不是孔洞
		int flag = 1;
		for (auto iter = connectionHolestemp[j].col_informations.begin(); iter != connectionHolestemp[j].col_informations.end(); iter++) {
			if (find(iter->begin(), iter->end(), mincolnum) != iter->end() ||
				find(iter->begin(), iter->end(), maxcolnum) != iter->end()) {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			continue;
		}
		//
		connectionOutput1.push_back(connectionHolestemp[j]);
	}

	//insInfo("timeholes-4, %.3f ms", insTime2(&tm0));


	//[5]Connection
	connection(connectionOutput1, connectionOutput);


	//insInfo("timeholes-5, %.3f ms", insTime2(&tm0));
	return true;
}



bool Getcontours::getholes(Region connectionsInput1_union1, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();


	//[1]小于3行的blob不会存在孔洞
	if (connectionsInput1_union1.area < 3) {
		return true;
	}


	//[1]计算当前子连通域的最大行号、最小行号、最大列号、最小列号
	int minrownum, maxrownum, mincolnum, maxcolnum;
	if (this->countmaxmin_rownum_colnum(connectionsInput1_union1, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
		return true;
	}
	//insInfo("timeholes-1, %.3f ms", insTime2(&tm0));


	//[2]提取当前的子连通域的最小外接矩形中的空隙
	Region connectionInside;
	connectionInside.rowstart = -1;
	connectionInside.rowend = -1;
	for (int r = connectionsInput1_union1.rowstart; r <= connectionsInput1_union1.rowend; r++) {
		vector<int>& thiscolnums = connectionsInput1_union1.col_informations[r - connectionsInput1_union1.rowstart];
		//
		if (thiscolnums.size() < 1) {
			if (connectionInside.rowstart == -1) {
				connectionInside.rowstart = r;
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			else {
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			continue;
		}
		vector<int> colholes;
		//[2-1]
		if (thiscolnums[0] > mincolnum) {
			colholes.push_back(mincolnum);
			colholes.push_back(thiscolnums[0] - 1);
		}
		//[2-2]
		for (int j = 1; j < thiscolnums.size() - 1; j += 2) {
			colholes.push_back(thiscolnums[j] + 1);
			colholes.push_back(thiscolnums[j + 1] - 1);
		}
		//[2-3]
		if (thiscolnums[thiscolnums.size() - 1] < maxcolnum) {
			colholes.push_back(thiscolnums[thiscolnums.size() - 1] + 1);
			colholes.push_back(maxcolnum);
		}
		//
		if (connectionInside.rowstart == -1) {
			connectionInside.rowstart = r;
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
		else {
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
	}

	//insInfo("timeholes-2, %.3f ms", insTime2(&tm0));


	//[3]筛选空隙中的孔洞
	vector <Region> connectionHolestemp;
	this->connection_4(connectionInside, connectionHolestemp);

	//insInfo("timeholes-3-1, %.3f ms", insTime2(&tm0));

	for (int j = 0; j < connectionHolestemp.size(); j++) {
		//[3-1]如果connectionsInput1[i]的最小行号和最大行号包含在内，则不是孔洞
		if (connectionHolestemp[j].rowstart == minrownum ||
			connectionHolestemp[j].rowend == maxrownum) {
			continue;
		}
		//[3-2]如果connectionsInput1[i]的最小列号和最大列号包含在内，则不是孔洞
		int flag = 1;
		for (auto iter = connectionHolestemp[j].col_informations.begin(); iter != connectionHolestemp[j].col_informations.end(); iter++) {
			if (find(iter->begin(), iter->end(), mincolnum) != iter->end() ||
				find(iter->begin(), iter->end(), maxcolnum) != iter->end()) {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			continue;
		}
		//
		connectionOutput.push_back(connectionHolestemp[j]);
	}

	//insInfo("timeholes-3-2, %.3f ms", insTime2(&tm0));


	////
	connection(connectionOutput, connectionOutput);
	////insInfo("timeholes, %.3f ms", insTime2(&tm0));
	return true;
}




bool Getcontours::fill_up(Region connectionsInput, Region& connectionOutput) {

	//[1]计算当前区域的最大行号、最小行号、最大列号、最小列号
	int minrownum, maxrownum, mincolnum, maxcolnum;
	if (this->countmaxmin_rownum_colnum(connectionsInput, minrownum, maxrownum, mincolnum, maxcolnum) == false) {
		return true;
	}
	//insInfo("fill_up-1, %.3f ms", insTime2(&tm0));



	//[2]提取当前的子连通域的最小外接矩形中的所有空隙
	Region connectionInside;
	connectionInside.rowstart = -1;
	connectionInside.rowend = -1;
	for (int r = connectionsInput.rowstart; r <= connectionsInput.rowend; r++) {
		vector<int>& thiscolnums = connectionsInput.col_informations[r - connectionsInput.rowstart];
		//
		if (thiscolnums.size() < 1) {
			if (connectionInside.rowstart == -1) {
				connectionInside.rowstart = r;
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			else {
				connectionInside.rowend = r;
				connectionInside.col_informations.push_back({ mincolnum, maxcolnum });
			}
			continue;
		}
		vector<int> colholes;
		//[2-1]
		if (thiscolnums[0] > mincolnum) {
			colholes.push_back(mincolnum);
			colholes.push_back(thiscolnums[0] - 1);
		}
		//[2-2]
		for (int j = 1; j < thiscolnums.size() - 1; j += 2) {
			colholes.push_back(thiscolnums[j] + 1);
			colholes.push_back(thiscolnums[j + 1] - 1);
		}
		//[2-3]
		if (thiscolnums[thiscolnums.size() - 1] < maxcolnum) {
			colholes.push_back(thiscolnums[thiscolnums.size() - 1] + 1);
			colholes.push_back(maxcolnum);
		}
		//
		if (connectionInside.rowstart == -1) {
			connectionInside.rowstart = r;
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
		else {
			connectionInside.rowend = r;
			connectionInside.col_informations.push_back(colholes);
		}
	}
	//insInfo("fill_up-2, %.3f ms", insTime2(&tm0));



	//Mat display(maxrownum, maxcolnum,CV_8UC1);
	//this->DrawConnection(display, connectionInside);




	//[3]筛选空隙中的孔洞
	vector <Region> connectionHolestemp;
	this->connection_4(connectionInside, connectionHolestemp);


	//insInfo("fill_up-3, %.3f ms", insTime2(&tm0));

	//
	vector<Region> connectionOutputs{ connectionsInput };
	for (int j = 0; j < connectionHolestemp.size(); j++) {
		//[3-1]如果connectionsInput1[i]的最小行号和最大行号包含在内，则不是孔洞
		if (connectionHolestemp[j].rowstart == minrownum ||
			connectionHolestemp[j].rowend == maxrownum) {
			continue;
		}
		//[3-2]如果connectionsInput1[i]的最小列号和最大列号包含在内，则不是孔洞
		int flag = 1;
		for (auto iter = connectionHolestemp[j].col_informations.begin(); iter != connectionHolestemp[j].col_informations.end(); iter++) {
			if (find(iter->begin(), iter->end(), mincolnum) != iter->end() ||
				find(iter->begin(), iter->end(), maxcolnum) != iter->end()) {
				flag = 0;
				break;
			}
		}
		if (flag == 0) {
			continue;
		}
		//
		connectionOutputs.push_back(connectionHolestemp[j]);
	}

	//insInfo("fill_up-4, %.3f ms", insTime2(&tm0));


	//[4]
	this->union1(connectionOutputs, connectionOutput);


	//insInfo("fill_up-5, %.3f ms", insTime2(&tm0));

	return true;
}



bool Getcontours::fill_up(const vector<Region> connectionsInput, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();

	//[1]Union
	Region connectionsInput1_union1;
	this->union1(connectionsInput, connectionsInput1_union1);


	//[2]
	Region connectionsInput1_union1_fill;
	this->fill_up(connectionsInput1_union1, connectionsInput1_union1_fill);


	//[3]Connection
	this->connection(connectionsInput1_union1_fill, connectionOutput);

	return true;
}



bool Getcontours::fill_up_h(const vector<Region> connectionsInput, vector<Region>& connectionOutput) {
	//[0]
	connectionOutput.clear();

	//[1]
	for (int i = 0; i < connectionsInput.size(); i++) {
		Region regionresulttemp;
		this->fill_up(connectionsInput[i], regionresulttemp);
		connectionOutput.push_back(regionresulttemp);
	}

	return true;
}



bool Getcontours::difference(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput) {
	//【1】
	//统计connectionsInput2_union1中出现的最小行号、最大行号
	int rowmin_2_union = connectionsInput2.rowstart;
	int rowmax_2_union = connectionsInput2.rowend;
	//
	if (connectionsInput2.col_informations.size() < 1) {
		connectionOutput = { connectionsInput1 };
		return true;
	}


	//【2】计算差值
	connectionOutput.clear();
	//【2-1】统计connectionsInput1覆盖的最小和最大行号
	int rowmin, rowmax, colmin, colmax;
	if (this->countmaxmin_rownum_colnum(connectionsInput1, rowmin, rowmax, colmin, colmax) == false) {
		return true;
	}

	//【2-2】如果当前connectionsInput1[a]从行数上与connectionsInput2_union1完全无交集，直接全部保存退出
	if (rowmax< rowmin_2_union || rowmin>rowmax_2_union) {
		connectionOutput.push_back(connectionsInput1);
		return true;
	}
	//【2-3】
	Region result_a;
	result_a.rowstart = -1;
	result_a.rowend = -1;
	for (int r = connectionsInput1.rowstart; r <= connectionsInput1.rowend; r++) {
		vector<int>& cols_2 = connectionsInput2.col_informations[r - rowmin_2_union];
		const vector<int>& cols_1 = connectionsInput1.col_informations[r - rowmin];

		if (r< rowmin_2_union || r>rowmax_2_union || cols_2.size() == 0) {
			//当connectionsInput2_union1中不存在当前行号时
			if (result_a.rowstart == -1) {
				result_a.rowstart = r;
				result_a.rowend = r;
				result_a.col_informations.push_back(connectionsInput1.col_informations[r - connectionsInput1.rowstart]);
			}
			else {
				result_a.rowend = r;
				result_a.col_informations.push_back(connectionsInput1.col_informations[r - connectionsInput1.rowstart]);
			}
			continue;
		}
		else {
			//当connectionsInput2_union1中存在当前行号时
			//[0]计算connectionsInput1[a]在当前行的最大列号
			int colmin, colmax;
			maxminelement(cols_1, colmax, colmin);
			//[1]
			vector<int> elements(colmax + 1);
			for (int i = 0; i < cols_1.size(); i += 2) {
				for (int j = cols_1[i]; j <= cols_1[i + 1]; j++) {
					elements[j] = 1;
				}
			}
			//[2]
			for (int i = 0; i < cols_2.size(); i += 2) {
				for (int j = max(colmin, cols_2[i]); j <= min(cols_2[i + 1], colmax); j++) {
					elements[j] = 0;
				}
			}
			//[3]整理当前行的游程情况
			vector<int> runnow;
			if (elements[0] == 1) {
				runnow.push_back(0);
				if (elements[1]==0) {
					runnow.push_back(0);
				}
			}



			for (int j = 1; j < elements.size() - 1; j++) {
				if (elements[j - 1] != 1 && elements[j] == 1) {
					runnow.push_back(j);
				}
				if (elements[j] == 1 && elements[j + 1] != 1) {
					runnow.push_back(j);
				}
			}
			if (elements[elements.size() - 1] == 1) {
				if (elements[elements.size() - 2] == 1) {
					runnow.push_back(elements.size() - 1);
				}
				else {
					runnow.push_back(elements.size() - 1);
					runnow.push_back(elements.size() - 1);
				}
			}

			//[5]保存当前行结果
			if (runnow.size() > 0) {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
			}
			else {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
			}
		}
	}
	//
	if (result_a.col_informations.size() > 0) {
		connectionOutput.push_back(result_a);
	}


	//【2-4】
	this->connection(connectionOutput, connectionOutput);


	return true;
}


bool Getcontours::difference(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<Region>& connectionOutput) {
	connectionOutput.clear();

	//
	Region connectionsInput1_union1, connectionsInput2_union1;
	this->union1(connectionsInput1, connectionsInput1_union1);
	this->union1(connectionsInput2, connectionsInput2_union1);

	//
	difference(connectionsInput1_union1, connectionsInput2_union1, connectionOutput);

	return true;
}

//halcon风格的difference,输入一组连通域，输出为每个连通域填充的结果与输入连通域一一对应
bool Getcontours::difference_h(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<vector<Region>>& connectionOutput) {
	connectionOutput.clear();
	Region  connectionsInput2_union1;
	this->union1(connectionsInput2, connectionsInput2_union1);
	//
	for (int i = 0; i < connectionsInput1.size(); i++) {
		vector<Region> connectionOutput_temp;
		this->difference(connectionsInput1[i], connectionsInput2_union1, connectionOutput_temp);
		//
		connectionOutput.push_back(connectionOutput_temp);
	}
	return true;
}



bool Getcontours::intersection(Region connectionsInput1, Region connectionsInput2, vector<Region>& connectionOutput) {
	connectionOutput.clear();


	//【1】
	int rowmin_2_union = connectionsInput2.rowstart;
	int rowmax_2_union = connectionsInput2.rowend;
	//
	if (connectionsInput1.col_informations.size() < 1 || connectionsInput2.col_informations.size() < 1) {
		connectionOutput = {};
		return true;
	}


	//【2】计算交集
	connectionOutput.clear();
	//【2-1】统计connectionsInput1覆盖的最小和最大行号
	int rowmin, rowmax, colmin, colmax;
	if (this->countmaxmin_rownum_colnum(connectionsInput1, rowmin, rowmax, colmin, colmax) == false) {
		return true;
	}

	//【2-2】如果当前connectionsInput1从行数上与connectionsInput2_union1完全无交集，结果置空退出
	if (rowmax< rowmin_2_union || rowmin>rowmax_2_union) {
		connectionOutput = {};
		return true;
	}


	//【2-3】
	Region result_a;
	result_a.rowstart = -1;
	result_a.rowend = -1;
	for (int r = connectionsInput1.rowstart; r <= connectionsInput1.rowend; r++) {
		vector<int>& cols_2 = connectionsInput2.col_informations[r - rowmin_2_union];
		const vector<int>& cols_1 = connectionsInput1.col_informations[r - rowmin];
		//
		if (r< rowmin_2_union || r>rowmax_2_union || cols_2.size() == 0) {
			//当connectionsInput2_union1中不存在当前行号时
			if (result_a.rowstart != -1) {
				result_a.rowend = r;
				result_a.col_informations.push_back({});
			}
			continue;
		}
		else {
			//当connectionsInput2_union1中存在当前行号时
			//[0]计算connectionsInput1[a]在当前行的最大列号
			int colmin, colmax;
			maxminelement(cols_1, colmax, colmin);
			//[1]
			vector<int> elements(colmax + 1);
			for (int i = 0; i < cols_1.size(); i += 2) {
				for (int j = cols_1[i]; j <= cols_1[i + 1]; j++) {
					elements[j] += 1;
				}
			}
			//[2]
			for (int i = 0; i < cols_2.size(); i += 2) {
				for (int j = max(colmin, cols_2[i]); j <= min(cols_2[i + 1], colmax); j++) {
					elements[j] += 1;
				}
			}
			//[3]整理当前行的游程情况
			vector<int> runnow;
			if (elements[0] == 2) {
				runnow.push_back(0);
				if (elements[1] != 2) {
					runnow.push_back(0);
				}
			}
			for (int j = 1; j < elements.size() - 1; j++) {
				if (elements[j - 1]  != 2 && elements[j] == 2) {
					runnow.push_back(j);
				}
				if (elements[j] == 2 && elements[j + 1] != 2) {
					runnow.push_back(j);
				}
			}
			if (elements[elements.size() - 1] == 2) {
				if (elements[elements.size() - 2]==2) {
					runnow.push_back(elements.size() - 1);
				}
				else {
					runnow.push_back(elements.size() - 1);
					runnow.push_back(elements.size() - 1);
				}
			}

			//[5]保存当前行结果
			if (runnow.size() > 0) {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back(runnow);
				}
			}
			else {
				if (result_a.rowstart == -1) {
					result_a.rowstart = r;
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
				else {
					result_a.rowend = r;
					result_a.col_informations.push_back({});
				}
			}
		}
	}
	//
	if (result_a.col_informations.size() > 0) {
		connectionOutput.push_back(result_a);
	}


	//【2-4】
	this->connection(connectionOutput, connectionOutput);


	return true;
}



bool Getcontours::intersection(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<Region>& connectionOutput) {
	connectionOutput.clear();
	//
	Region connectionsInput1_union1, connectionsInput2_union1;
	this->union1(connectionsInput1, connectionsInput1_union1);
	this->union1(connectionsInput2, connectionsInput2_union1);
	//insInfo("intersection-1, %.3f ms", insTime2(&tm0));
	//
	intersection(connectionsInput1_union1, connectionsInput2_union1, connectionOutput);
	//insInfo("intersection-2, %.3f ms", insTime2(&tm0));

	return true;
}



bool Getcontours::intersection_h(const vector<Region> connectionsInput1, const vector<Region> connectionsInput2, vector<vector<Region>>& connectionOutput) {
	connectionOutput.clear();
	Region  connectionsInput2_union1;
	this->union1(connectionsInput2, connectionsInput2_union1);
	//
	for (int i = 0; i < connectionsInput1.size(); i++) {
		vector<Region> connectionOutput_temp;
		this->intersection(connectionsInput1[i], connectionsInput2_union1, connectionOutput_temp);
		//
		connectionOutput.push_back(connectionOutput_temp);
	}
	return true;
}




void Getcontours::DrawConnection(cv::Mat& ImageDisp, vector<Region>& connections) {
	if (ImageDisp.channels() == 3) {
		return;
	}
	ImageDisp.setTo(0);
	//
	int width = ImageDisp.cols;
	int height = ImageDisp.rows;
	//绘制结果
	for (int i = 0; i < connections.size(); i++) {
		for (int j = 0; j < connections[i].col_informations.size(); j++) {
			for (int k = 0; k < connections[i].col_informations[j].size(); k += 2) {
				for (int p = connections[i].col_informations[j][k]; p <= connections[i].col_informations[j][k + 1]; p++) {
					ImageDisp.at <uchar>(connections[i].rowstart + j, p) = max(i % 255, 1);
				}
			}
		}
	}
	return;
}



void Getcontours::DrawConnection(cv::Mat& ImageDisp, Region& connection) {
	if (ImageDisp.channels() == 3) {
		return;
	}
	ImageDisp.setTo(0);
	//
	int width = ImageDisp.cols;
	int height = ImageDisp.rows;
	//绘制结果
	for (int j = 0; j < connection.col_informations.size(); j++) {
		for (int k = 0; k < connection.col_informations[j].size(); k += 2) {
			for (int p = connection.col_informations[j][k]; p <= connection.col_informations[j][k + 1]; p++) {
				ImageDisp.at <uchar>(connection.rowstart + j, p) = 255;
			}
		}
	}
	return;
}





void Getcontours::seletshapeproto(vector<Region>& regions, cv::Mat& imagepattern, vector<Region>& regionsresult) {
	regionsresult.clear();
	//
	for (int ind = 0; ind < regions.size(); ind++) {
		auto region = regions[ind];
		int Ifdrawed = 0;
		for (int r = region.rowstart; r <= region.rowend; r++) {
			for (int cinfor = 0; cinfor < region.col_informations[r - region.rowstart].size(); cinfor += 2) {
				for (int c = region.col_informations[r - region.rowstart][cinfor]; c <= region.col_informations[r - region.rowstart][cinfor + 1]; c++) {
					if (imagepattern.at<uchar>(r, c) > 0) {
						//绘制当前region并跳出开始处理下个region
						regionsresult.push_back(region);
						//
						Ifdrawed = 1;
						break;
					}
				}
				if (Ifdrawed == 1) {
					break;
				}
			}
			if (Ifdrawed == 1) {
				break;
			}
		}
	}
}





void Getcontours::seletshapeproto(vector<Region>& regions, vector<Region>& patterns, vector<Region>& regionsresult) {
	regionsresult.clear();
	//
	for (int a = 0; a < regions.size(); a++) {
		Region& region = regions[a];
		int flagintersection = 0;
		//
		for (int j = 0; j < patterns.size(); j++) {
			//
			Region& region2 = patterns[j];
			//有没有行上的交集
			if (region2.rowstart > region.rowend || region2.rowend < region.rowstart) {
				continue;
			}
			//遍历有交集的行，判断对应行上列有没有交集
			for (int r1 = region.rowstart; r1 <= region.rowend; r1++) {
				for (int r2 = region2.rowstart; r2 <= region2.rowend; r2++) {
					if (r1 == r2) {
						//开始判断列
						for (int cf1 = 0; cf1 < region.col_informations[r1 - region.rowstart].size(); cf1 += 2) {
							for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2.rowstart].size(); cf2 += 2) {
								if (region.col_informations[r1 - region.rowstart][cf1] <= region2.col_informations[r2 - region2.rowstart][cf2 + 1] &&
									region.col_informations[r1 - region.rowstart][cf1 + 1] >= region2.col_informations[r2 - region2.rowstart][cf2]
									) {
									flagintersection = 1;
									break;
								}
							}
							if (flagintersection == 1) {
								break;
							}
						}
						if (flagintersection == 1) {
							break;
						}
					}
				}
				if (flagintersection == 1) {
					break;
				}
			}
			if (flagintersection == 1) {
				break;
			}
		}
		if (flagintersection == 1) {
			regionsresult.push_back(region);
		}
	}
}






void Getcontours::seletshapeproto(vector<Region>& regions, Region& pattern, vector<Region>& regionsresult) {
	regionsresult.clear();
	//

	Region& region2 = pattern;
	//
	for (int a = 0; a < regions.size(); a++) {
		Region& region = regions[a];
		int flagintersection = 0;
		//
			//有没有行上的交集
		if (region2.rowstart > region.rowend || region2.rowend < region.rowstart) {
			continue;
		}
		//遍历有交集的行，判断对应行上列有没有交集
		for (int r1 = region.rowstart; r1 <= region.rowend; r1++) {
			for (int r2 = region2.rowstart; r2 <= region2.rowend; r2++) {
				if (r1 == r2) {
					//开始判断列
					for (int cf1 = 0; cf1 < region.col_informations[r1 - region.rowstart].size(); cf1 += 2) {
						for (int cf2 = 0; cf2 < region2.col_informations[r2 - region2.rowstart].size(); cf2 += 2) {
							if (region.col_informations[r1 - region.rowstart][cf1] <= region2.col_informations[r2 - region2.rowstart][cf2 + 1] &&
								region.col_informations[r1 - region.rowstart][cf1 + 1] >= region2.col_informations[r2 - region2.rowstart][cf2]
								) {
								flagintersection = 1;
								break;
							}
						}
						if (flagintersection == 1) {
							break;
						}
					}
					if (flagintersection == 1) {
						break;
					}
				}
			}
			if (flagintersection == 1) {
				regionsresult.push_back(region);
			}
		}
	}
}
