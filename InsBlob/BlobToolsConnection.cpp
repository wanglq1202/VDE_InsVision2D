#include"pch.h"
#include"BlobTools.h"




//【1】建立树关系
//bool BlobTools::GetConnectionByContours(vector<vector<vector<cv::Point>>>& Blobs, vector<vector<vector<cv::Point>>>& Holes,
//	map<int, vector<int>>& BlobsRelation, map<int, vector<int>>& HolesRelation, vector<bool>& ConnectivityLabels) {
//	Blobs.clear();
//	Holes.clear();
//	BlobsRelation.clear();
//	HolesRelation.clear();
//	//
//	vector<int> labels(Contours.size(), 0);
//	ConnectivityLabels.clear();
//	ConnectivityLabels.insert(ConnectivityLabels.end(), labels.begin(), labels.end());
//	//【1】建立斑点的数据结构和关系
//	for (int i = 0; i < Contours.size(); i++) {
//		//if (Contours[i].size()<10) {
//		//	continue;
//		//}
//		if (HierarchyOri[i][3] == -1) {
//			//[1]当前轮廓无父轮廓，说明当前要开启一个新的blob
//			vector<vector<cv::Point>> Blob;
//			Blob.push_back(Contours[i]);
//			vector<int> BlobRelation;
//			ConnectivityLabels[i] = 1;  //属性设为斑点
//			if (HierarchyOri[i][2] == -1) {
//				//[1-1]当前轮廓无子轮廓，说明当前是一个独立轮廓，保存跳出
//				Blobs.push_back(Blob);
//				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//				continue;
//			}
//			else {
//				//[1-2]当前轮廓存在子轮廓，那么需要判断有多少子轮廓属于当前的轮廓,都加入当前blob
//				for (int j = 0; j < HierarchyOri.size(); j++) {
//					if (HierarchyOri[j][3] == i) {
//						//如果其余轮廓的父轮廓为当前轮廓，全部加入当前blob
//						Blob.push_back(Contours[j]);
//						BlobRelation.push_back(j);
//					}
//				}
//				Blobs.push_back(Blob);
//				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//				continue;
//			}
//		}
//		else {
//			//[2]如果当前轮廓存在父轮廓，判断它属于几级子轮廓，如果为[0,2,4,6...]级，则需要新建blob
//			int a = HierarchyOri[i][3];    //当前轮廓的父轮廓索引
//			int Flag = 1;
//			while (HierarchyOri[a][3] != -1) {
//				Flag += 1;
//				a = HierarchyOri[a][3];
//			}
//			if (Flag % 2 == 0) {
//				//[2-1]需要新建blob
//				vector<vector<cv::Point>> Blob;
//				Blob.push_back(Contours[i]);
//				vector<int> BlobRelation;
//				ConnectivityLabels[i] = 1;  //属性设为斑点
//				if (HierarchyOri[i][2] == -1) {
//					//[2-1-1]当前轮廓无子轮廓，说明当前是一个独立轮廓构成的blob，保存跳出
//					Blobs.push_back(Blob);
//					BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//					continue;
//				}
//				else {
//					//[2-1-2]当前轮廓存在子轮廓，那么需要判断有多少子轮廓属于当前的轮廓,都加入当前blob
//					for (int j = 0; j < HierarchyOri.size(); j++) {
//						if (HierarchyOri[j][3] == i) {
//							//如果其余轮廓的父轮廓为当前轮廓，全部加入当前blob
//							Blob.push_back(Contours[j]);
//							BlobRelation.push_back(j);
//						}
//					}
//					Blobs.push_back(Blob);
//					BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//					continue;
//				}
//				continue;
//			}
//		}
//	}
//
//	//【2】建立孔洞的数据结构和关系
//	for (int i = 0; i < ConnectivityLabels.size(); i++) {
//		if (ConnectivityLabels[i] == 0) {
//			//创建一个孔洞结构
//			vector<vector<cv::Point>> Hole;
//			Hole.push_back(Contours[i]);
//			vector<int> HoleRelation;
//			//判断哪些blob的父轮廓是当前孔洞
//			for (int j = 0; j < ConnectivityLabels.size(); j++) {
//				if (ConnectivityLabels[j] == 1) {
//					if (HierarchyOri[j][3] == i) {
//						Hole.push_back(Contours[j]);
//						HoleRelation.push_back(j);
//					}
//				}
//			}
//			//加入当前孔洞结构
//			Holes.push_back(Hole);
//			HolesRelation.insert(pair<int, vector<int>>(i, HoleRelation));
//		}
//	}
//	return true;
//}
//




//bool BlobTools::GetConnectionByContours(vector<vector<vector<cv::Point>>>& Blobs, vector<vector<vector<cv::Point>>>& Holes,
//	map<int, vector<int>>& BlobsRelation, map<int, vector<int>>& HolesRelation, vector<bool>& ConnectivityLabels) {
//	//Blobs.clear();
//	//Holes.clear();
//	BlobsRelation.clear();
//	HolesRelation.clear();
//
//	//创建ConnectivityLabels
//	vector<int> labels(this->ContoursAreaAllowedIndex.size(), 0);
//	ConnectivityLabels.clear();
//	ConnectivityLabels.insert(ConnectivityLabels.end(), labels.begin(), labels.end());
//	//【1】建立斑点的数据结构和关系
//	for (int i = 0; i < Contours.size(); i++) {
//		//
//		if (Hierarchy[i][3] == -1) {
//			//[1]当前轮廓无父轮廓，说明当前要开启一个新的blob
//			//vector<vector<cv::Point>> Blob;
//			//Blob.push_back(ContoursOri[i]);
//			vector<int> BlobRelation;
//			ConnectivityLabels[i] = 1;  //属性设为斑点
//			if (Hierarchy[i][2] == -1) {
//				//[1-1]当前轮廓无子轮廓，说明当前是一个独立轮廓，保存跳出
//				//Blobs.push_back(Blob);
//				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//				continue;
//			}
//			else {
//				//[1-2]当前轮廓存在子轮廓，那么需要判断有多少子轮廓属于当前的轮廓,都加入当前blob
//				for (int j = 0; j < Hierarchy.size(); j++) {
//					if (Hierarchy[j][3] == this->ContoursAreaAllowedIndex[i]) {
//						//如果其余轮廓的父轮廓为当前轮廓，全部加入当前blob
//						//Blob.push_back(ContoursOri[j]);
//						BlobRelation.push_back(this->ContoursAreaAllowedIndex[j]);
//					}
//				}
//				//Blobs.push_back(Blob);
//				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//				continue;
//			}
//		}
//		else {
//			//[2]如果当前轮廓存在父轮廓，判断它属于几级子轮廓，如果为[0,2,4,6...]级，则需要新建blob
//			int a = Hierarchy[i][3];    //当前轮廓的父轮廓索引
//			int Flag = 1;
//			while (HierarchyOri[a][3] != -1) {
//				Flag += 1;
//				a = HierarchyOri[a][3];
//			}
//			if (Flag % 2 == 0) {
//				//[2-1]需要新建blob
//				//vector<vector<cv::Point>> Blob;
//				//Blob.push_back(ContoursOri[i]);
//				vector<int> BlobRelation;
//				ConnectivityLabels[i] = 1;  //属性设为斑点
//				if (Hierarchy[i][2] == -1) {
//					//[2-1-1]当前轮廓无子轮廓，说明当前是一个独立轮廓构成的blob，保存跳出
//					//Blobs.push_back(Blob);
//					BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//					continue;
//				}
//				else {
//					//[2-1-2]当前轮廓存在子轮廓，那么需要判断有多少子轮廓属于当前的轮廓,都加入当前blob
//					for (int j = 0; j < Hierarchy.size(); j++) {
//						if (Hierarchy[j][3] == this->ContoursAreaAllowedIndex[i]) {
//							//如果其余轮廓的父轮廓为当前轮廓，全部加入当前blob
//							//Blob.push_back(ContoursOri[j]);
//							BlobRelation.push_back(this->ContoursAreaAllowedIndex[j]);
//						}
//					}
//					//Blobs.push_back(Blob);
//					BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//					continue;
//				}
//				continue;
//			}
//		}
//	}
//
//	//【2】建立孔洞的数据结构和关系
//	for (int i = 0; i < ConnectivityLabels.size(); i++) {
//		if (ConnectivityLabels[i] == 0) {
//			//创建一个孔洞结构
//			//vector<vector<cv::Point>> Hole;
//			//Hole.push_back(ContoursOri[this->ContoursAreaAllowedIndex[i]]);
//			vector<int> HoleRelation;
//			//判断哪些blob的父轮廓是当前孔洞
//			for (int j = 0; j < ConnectivityLabels.size(); j++) {
//				if (ConnectivityLabels[j] == 1) {
//					if (Hierarchy[j][3] == this->ContoursAreaAllowedIndex[i]) {
//						//Hole.push_back(ContoursOri[j]);
//						HoleRelation.push_back(this->ContoursAreaAllowedIndex[j]);
//					}
//				}
//			}
//			//加入当前孔洞结构
//			//Holes.push_back(Hole);
//			HolesRelation.insert(pair<int, vector<int>>(i, HoleRelation));
//		}
//	}
//	return true;
//}
//



//【2023.06.21】加速前备份
//bool BlobTools::GetConnectionByContours(map<int, vector<int>>& BlobsRelation, map<int, vector<int>>& HolesRelation, vector<bool>& ConnectivityLabels) {
//	//Blobs.clear();
//	//Holes.clear();
//	BlobsRelation.clear();
//	HolesRelation.clear();
//
//	//创建ConnectivityLabels
//	vector<bool> labels(this->ContoursAreaAllowedIndex.size(), 0);
//	ConnectivityLabels = labels;
//	//【1】建立斑点的数据结构和关系
//	for (int i = 0; i < Contours.size(); ++i) {
//		//
//		if (this->Hierarchy_1[i] == -1) {
//			//[1]当前轮廓无父轮廓，说明当前要开启一个新的blob
//			vector<int> BlobRelation;
//			ConnectivityLabels[i] = 1;  //属性设为斑点
//			if (Hierarchy[i][0] == -1) {
//				//[1-1]当前轮廓无子轮廓，说明当前是一个独立轮廓，保存跳出
//				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//				continue;
//			}
//			else {
//				//[1-2]当前轮廓存在子轮廓，那么需要判断有多少子轮廓属于当前的轮廓,都加入当前blob
//				for (int j = 0; j < Hierarchy.size(); ++j) {
//					if (this->Hierarchy_1[j] == this->ContoursAreaAllowedIndex[i]) {
//						//如果其余轮廓的父轮廓为当前轮廓，全部加入当前blob
//						BlobRelation.push_back(j);
//					}
//				}
//				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//				continue;
//			}
//		}
//		else {
//			//[2]如果当前轮廓存在父轮廓，判断它属于几级子轮廓，如果为[0,2,4,6...]级，则需要新建blob
//			int a = this->Hierarchy_1[i];    //当前轮廓的父轮廓索引
//			int Flag = 1;
//			while (HierarchyOri[a][1] != -1) {
//				Flag += 1;
//				a = HierarchyOri[a][1];
//			}
//			if (Flag % 2 == 0) {
//				//[2-1]需要新建blob
//				vector<int> BlobRelation;
//				ConnectivityLabels[i] = 1;  //属性设为斑点
//				if (Hierarchy[i][0] == -1) {
//					//[2-1-1]当前轮廓无子轮廓，说明当前是一个独立轮廓构成的blob，保存跳出
//					BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//					continue;
//				}
//				else {
//					//[2-1-2]当前轮廓存在子轮廓，那么需要判断有多少子轮廓属于当前的轮廓,都加入当前blob
//					int indexOri = this->ContoursAreaAllowedIndex[i];
//					for (int j = 0; j < Hierarchy.size(); ++j) {
//						if (this->Hierarchy_1[j] == indexOri) {
//							//如果其余轮廓的父轮廓为当前轮廓，全部加入当前blob
//							BlobRelation.push_back(j);
//						}
//					}
//					BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
//					continue;
//				}
//				continue;
//			}
//		}
//	}
//
//	//【2】建立孔洞的数据结构和关系
//	for (int i = 0; i < ConnectivityLabels.size(); ++i) {
//		if (ConnectivityLabels[i] == 0) {
//			//创建一个孔洞结构
//			vector<int> HoleRelation;
//			//判断哪些blob的父轮廓是当前孔洞
//			int indexOri = this->ContoursAreaAllowedIndex[i];
//			for (int j = 0; j < ConnectivityLabels.size(); j++) {
//				if (ConnectivityLabels[j] == 1) {
//					if (this->Hierarchy_1[j] == indexOri) {
//						HoleRelation.push_back(j);
//					}
//				}
//			}
//			//加入当前孔洞结构
//			HolesRelation.insert(pair<int, vector<int>>(i, HoleRelation));
//		}
//	}
//	return true;
//}







bool InsBlob::GetConnectionByContours(map<int, vector<int>>& BlobsRelation, map<int, vector<int>>& HolesRelation, vector<bool>& ConnectivityLabels) {
	//Blobs.clear();
	//Holes.clear();
	BlobsRelation.clear();
	HolesRelation.clear();

	//创建ConnectivityLabels
	vector<bool> labels(this->ContoursAreaAllowedIndex.size(), 0);
	ConnectivityLabels = labels;
	//【1】建立斑点的数据结构和关系
	//【1-1】
	for (int i = 0; i < Contours.size(); ++i) {
		//
		if (this->Hierarchy_1[i] == -1) {
			//[1]当前轮廓无父轮廓，说明当前要开启一个新的blob
			vector<int> BlobRelation;
			ConnectivityLabels[i] = 1;  //属性设为斑点
			BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
		}
		else {
			//[2]如果当前轮廓存在父轮廓，判断它属于几级子轮廓，如果为[0,2,4,6...]级，则需要新建blob
			int a = this->Hierarchy_1[i];    //当前轮廓的父轮廓索引
			int Flag = 1;
			while (HierarchyOri[a] != -1) {
				Flag += 1;
				a = HierarchyOri[a];
			}
			if (Flag % 2 == 0) {
				//[2-1]需要新建blob
				vector<int> BlobRelation;
				ConnectivityLabels[i] = 1;  //属性设为斑点
				BlobsRelation.insert(pair<int, vector<int>>(i, BlobRelation));
				continue;
			}
		}
	}


	//【2】建立孔洞的数据结构和关系
	for (int i = 0; i < ConnectivityLabels.size(); ++i) {
		if (ConnectivityLabels[i] == 0) {
			//创建一个孔洞结构
			vector<int> HoleRelation;
			HolesRelation.insert(pair<int, vector<int>>(i, HoleRelation));
		}
	}
	for (int j = 0; j < this->Hierarchy_1.size(); ++j) {
		int temp_father = this->Hierarchy_1[j];
		if (temp_father != -1) {
			//存在父轮廓
			if (BlobsRelation.count(temp_father) == 1) {
				BlobsRelation.at(temp_father).push_back(j);
				continue;
			}
			//存在父轮廓
			if (HolesRelation.count(temp_father) == 1) {
				HolesRelation.at(temp_father).push_back(j);
				continue;
			}

		}
	}
	return true;
}
