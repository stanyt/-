#include "stdafx.h"
#include "Reality.h"
#include "math.h"

CReality::CReality()
{
	vn[0] = -0.45; vn[1] = 0; vn[2] = 0.9;//初始化视线向量
	m_count = 0;
	ira = 0; iga = 0; iba = 0;
}

//////////////////////////////////////////////////////////
/*                  场景\光照设置                      */
//////////////////////////////////////////////////////////
void CReality::AddObject3D(CObject3D* pObject) //添加要计算光照的物体
{
	m_count++;
	for (int i = 0; i < pObject->m_SurfaceList.GetSize(); i++)
	{
		TriSurface surface = (TriSurface)pObject->m_SurfaceList.GetAt(i);
		if (GetVectorPM(surface.normal, vn) >= 0)//背向视点方向的面不可见
		{
			surface.no = m_count;//设置当前面对应的光照参数
			m_SurfaceList.Add(surface); //将可见面添加到Surface列表
		}
	}

	m_ParamList.Add(pObject->m_Param);//设置物体参数
}

void CReality::AddLight(LightParam lightParam)//添加光源
{
	//计算距离衰减
	double f = 1.0 / (lightParam.c1 + lightParam.c2 * lightParam.m_distance +
		lightParam.c3 * lightParam.m_distance * lightParam.m_distance);
	if (f <= 0 || f > 1)
		f = 1.0;
	lightParam.f = f;
	m_LightList.Add(lightParam);//添加到光源列表中
}

void CReality::SetIA(double r, double g, double b)//设置泛光强度
{
	ira = r; iga = g; iba = b;
}

CPoint CReality::Projection(Point3D p3d)//计算三维坐标点的投影点
{
	CPoint point;
	float alpha = 0.0;
	point.x = (long)(p3d.pos[0] + p3d.pos[2] * 0.5 * cos(alpha));
	point.y = 800 - (long)(p3d.pos[1] + p3d.pos[2] * 0.5 * sin(alpha));
	return point;
}

void CReality::Clear()//清除当前设置的物体和光源
{
	m_SurfaceList.RemoveAll();
	m_LightList.RemoveAll();
	m_ParamList.RemoveAll();
	m_count = 0;
}

//////////////////////////////////////////////////////////
/*                      光照模型                      */
//////////////////////////////////////////////////////////

//！！！！！完成以下函数！！！！！
void CReality::Lambert(CDC* pDC)//Lambert漫反射光照模型
{
	int no = 0;
	double kra, kga, kba;//RGB分量的泛光反射率
	double krd, kgd, kbd;//RGB分量的漫反射率
	double cosnl;//物体表面单位法向量与入射光单位向量间夹角的余弦值
	double ird, igd, ibd;//物体表面三角面反射的三颜色光强度
	vec3d lv;//入射光单位向量

	for (int i = 0; i < m_SurfaceList.GetSize(); i++)//循环处理每一个三角面
	{
		TriSurface surface = (TriSurface)m_SurfaceList.GetAt(i);//获取第i个三角面
		if (no != surface.no)//获取当前物体的光照参数
		{
			no = surface.no;
			Param param = (Param)m_ParamList.GetAt(no - 1);
			kra = param.kra; kga = param.kga; kba = param.kba; //获取泛光反射率
			krd = param.krd; kgd = param.kgd; kbd = param.kbd;//获取漫反射率
		}

		//计算物体表面三角面反射的三颜色光强度
		ird = ira * kra;//r分量的泛光光强
		igd = iga * kga;//补充语句;//g分量的泛光光强
		ibd = iba * kba;//补充语句; //b分量的泛光光强

		for (int j = 0; j < m_LightList.GetSize(); j++)//循环光源列表
		{
			LightParam light = (LightParam)m_LightList.GetAt(j);//获得光源参数
			lv[0] = light.xn;//入射光向量的x分量
			lv[1] = light.yn;//补充语句;//入射光向量的y分量
			lv[2] = light.zn;//补充语句; //入射光向量的z分量

			cosnl = GetVectorPM(surface.normal, lv);//计算物体表面单位法向量与入射光单位向量间夹角的余弦值
			//累加计算物体表面在多个光源照射下的三颜色分量光强度
			ird = ird + light.f * krd * light.irl * cosnl; //叠加漫反射光强度
			igd = igd + light.f * kgd * light.igl * cosnl;//完成语句
			ibd = ibd + light.f * kbd * light.ibl * cosnl;//完成语句
		}
		if (ird < 0) ird = 0; if (ird > 255) ird = 255;
		if (igd < 0) igd = 0; if (igd > 255) igd = 255;
		if (ibd < 0) ibd = 0; if (ibd > 255) ibd = 255;
		//计算三角面的投影
		CPoint p[3];
		for (int i = 0; i < 3; i++)
			p[i] = Projection(surface.v[i]);
		//绘制三角面
		CPen pen(PS_SOLID, 1, RGB((int)ird, (int)igd, (int)ibd));
		CBrush brush(RGB((int)ird, (int)igd, (int)ibd));
		pDC->SelectObject(&pen);
		pDC->SelectObject(&brush);
		pDC->Polygon(p, 3);
		brush.DeleteObject();
		pen.DeleteObject();
	}
}

//！！！！！完成以下函数！！！！！
void CReality::Phong(CDC* pDC)//Phong光照模型
{
	int no = 0;
	double kra, kga, kba;//物体表面三颜色分量的泛光反射率
	double krd, kgd, kbd;//物体表面三颜色分量的漫反射率
	double krs, kgs, kbs;//物体表面的三颜色分量的镜面反射率

	int n;//镜面高光指数
	vec3d hn;//理想镜面法向量
	double cosnl;//物体表面单位法向量与入射光单位向量间夹角的余弦值
	double cosnh;//物体表面单位法向量与理想镜面法向量夹角的余弦值
	double ird, igd, ibd;//物体表面三角面反射的三颜色光强度

	vec3d lv;//入射光单位向量

	for (int i = 0; i < m_SurfaceList.GetSize(); i++)//循环处理每一个三角面
	{
		TriSurface surface = m_SurfaceList.GetAt(i);//获取第i个三角面
		if (no != surface.no)//获取当前物体的光照参数
		{
			no = surface.no;
			Param param = (Param)m_ParamList.GetAt(no - 1);
			kra = param.kra; kga = param.kga; kba = param.kba; //获取泛光反射系数//环境光
			krd = param.krd; kgd = param.kgd; kbd = param.kbd;//获取漫反射系数
			krs = param.krs; kgs = param.kgs; kbs = param.kbs;//?;?;?;//镜面反射系数
			n = param.n;//高光指数
		}
		/*i*d系数是系统环境光系数*/
		//计算物体表面三角面反射的三颜色光强度
		ird = ira * kra;//泛光分量
		igd = iga * kga;
		ibd = iba * kba;
		for (int j = 0; j < m_LightList.GetSize(); j++)//循环光源列表
		{
			LightParam light = (LightParam)m_LightList.GetAt(j);//获取第i个光源参数
			lv[0] = light.xn; //入射光向量lv
			lv[1] = light.yn;
			lv[2] = light.zn;
			cosnl = GetVectorPM(surface.normal, lv);//计算物体表面单位法向量与入射光单位向量间夹角的余弦值
			for (int k = 0; k < 3; k++)//计算理想镜面法向量
				hn[k] = (lv[k] + vn[k]) / 2;
			cosnh = GetVectorPM(surface.normal, hn);//计算物体表面单位法向量与理想镜面法向量夹角的余弦值
			cosnh = pow(cosnh, n);//计算cosnh的n次幂
			//累加计算物体表面在多个光源照射下的三颜色分量光强度
			ird = ird + light.f * (krd * light.irl * cosnl + krs * light.irl * cosnh);//叠加漫反射光强和镜面反射光强度
			igd = igd + light.f * (kgd * light.igl * cosnl + kgs * light.igl * cosnh);
			ibd = ibd + light.f * (kbd * light.ibl * cosnl + kbs * light.ibl * cosnh);
		}
		if (ird < 0) ird = 0; if (ird > 255) ird = 255;
		if (igd < 0) igd = 0; if (igd > 255) igd = 255;
		if (ibd < 0) ibd = 0; if (ibd > 255) ibd = 255;
		//计算三角面的投影
		CPoint p[3];
		for (int i = 0; i < 3; i++)
			p[i] = Projection(surface.v[i]);
		//绘制三角面
		CPen pen(PS_SOLID, 1, RGB((int)ird, (int)igd, (int)ibd));
		CBrush brush(RGB((int)ird, (int)igd, (int)ibd));
		pDC->SelectObject(&pen);
		pDC->SelectObject(&brush);
		pDC->Polygon(p, 3);
		brush.DeleteObject();
		pen.DeleteObject();
	}
}

//！！！！！完成以下函数！！！！！
COLORREF CReality::PhongValue(int no, vec3d normal)//计算指定向量点的Phong光照颜色
{
	double kra, kga, kba;//物体表面三颜色分量的泛光反射率
	double krd, kgd, kbd;//物体表面三颜色分量的漫反射率
	double krs, kgs, kbs;//物体表面三颜色分量的镜面反射率
	int n;//镜面高光指数

	vec3d hn;//理想镜面法向量
	double cosnl;//物体表面单位法向量与入射光单位向量间夹角的余弦值
	double cosnh;//物体表面单位法向量与理想镜面法向量夹角的余弦值
	double ird, igd, ibd;//物体表面三角面反射的三颜色光强度
	vec3d lv;//入射光单位向量

	//获得当前物体的参数
	Param param = (Param)m_ParamList.GetAt(no - 1);
	kra = param.kra; kga = param.kga; kba = param.kba;
	krd = param.krd; kgd = param.kgd; kbd = param.kbd;
	krs = param.krs; kgs = param.kgs; kbs = param.kbs;
	n = param.n;

	//计算物体表面三角面反射的三颜色光强度
	ird = ira * kra;//泛光光强
	igd = iga * kga;
	ibd = iba * kba;
	for (int j = 0; j < m_LightList.GetSize(); j++)//循环光源列表
	{
		LightParam light = (LightParam)m_LightList.GetAt(j);//获取第i个光源参数
		lv[0] = light.xn;//入射光向量
		lv[1] = light.yn;
		lv[2] = light.zn;
		cosnl = GetVectorPM(normal, lv);//计算物体表面单位法向量与入射光单位向量间夹角的余弦值
		for (int i = 0; i < 3; i++)//计算理想镜面法向量
			hn[i] = (lv[i] + vn[i]) / 2;
		cosnh = GetVectorPM(normal, hn);//计算物体表面单位法向量与理想镜面法向量夹角的余弦值
		cosnh = pow(cosnh, n);//计算cosnh的n次幂

		//累加计算物体表面在多个光源照射下的三颜色分量光强度
		ird = ird + light.f * (krd * light.irl * cosnl + krs * light.irl * cosnh);
		igd = igd + light.f * (kgd * light.igl * cosnl + kgs * light.igl * cosnh);
		ibd = ibd + light.f * (kbd * light.ibl * cosnl + kbs * light.ibl * cosnh);
	}

	if (ird < 0) ird = 0; if (ird > 255) ird = 255;
	if (igd < 0) igd = 0; if (igd > 255) igd = 255;
	if (ibd < 0) ibd = 0; if (ibd > 255) ibd = 255;
	return RGB((int)ird, (int)igd, (int)ibd);
}


//////////////////////////////////////////////////////////
/*                      着色方法                      */
//////////////////////////////////////////////////////////

void CReality::GouraudShading(CDC* pDC)//Gouraud着色方法
{
	CPoint proj;//顶点的投影
	for (int i = 0; i < m_SurfaceList.GetSize(); i++)//循环三角面列表
	{
		TriSurface surface = (TriSurface)m_SurfaceList.GetAt(i);//获取物体表面三角面
		for (int j = 0; j < 3; j++)
		{
			proj = Projection(surface.v[j]); //计算三个顶点的投影
			surface.v[j].pp[0] = proj.x;
			surface.v[j].pp[1] = proj.y;
		}
		sort(surface.v);//对三个顶点的信息进行排序
		CInterpolate(pDC, surface.no, surface.v);//三角形内部颜色插值
	}
}

void CReality::sort(Point3D v[])//对三角面的顶点按投影坐标y从小至大进行排序
{
	//冒泡法排序
	if (v[0].pp[1] > v[1].pp[1])//投影的y坐标比较
		interchange(v[0], v[1]);//交换v0与v1
	if (v[1].pp[1] > v[2].pp[1])
		interchange(v[1], v[2]);//交换v1与v2
	if (v[0].pp[1] > v[1].pp[1])//投影的y坐标比较
		interchange(v[0], v[1]);
}

void CReality::interchange(Point3D& v1, Point3D& v2)//交换两个顶点的投影和法向量
{
	long proj;
	double n;
	for (int i = 0; i < 3; i++)//交换法向量
	{
		n = v1.normal[i];
		v1.normal[i] = v2.normal[i];
		v2.normal[i] = n;
	}
	for (int i = 0; i < 2; i++)//交换投影
	{
		proj = v1.pp[i];
		v1.pp[i] = v2.pp[i];
		v2.pp[i] = proj;
	}
}

//！！！！！完成以下函数！！！！！
void CReality::CInterpolate(CDC* pDC, int no, Point3D v[])//三角形内部颜色插值
{
	long x0, x1, x2, y0, y1, y2; //三个顶点的投影坐标
	double xa, xb; //插值点的x坐标
	double f01, f02, f12;//三条直线斜率的倒数

	int clr[3][3];//三个顶点的RGB分量
	double Ia[3], Ib[3];//插值点a,b的RGB分量
	COLORREF c[3];//三个顶点的颜色值

	vec3d n[3];//三个顶点的法向

	for (int i = 0; i < 3; i++)//获取三个顶点的法向
		for (int j = 0; j < 3; j++)
			n[i][j] = v[i].normal[j];
	for (int i = 0; i < 3; i++)//计算三个顶点的颜色值
	{
		c[i] = PhongValue(no, n[i]);
		clr[i][0] = GetRValue(c[i]);
		clr[i][1] = GetGValue(c[i]);
		clr[i][2] = GetBValue(c[i]);
	}

	//获取三个顶点的投影坐标
	x0 = v[0].pp[0]; y0 = v[0].pp[1];//v0
	x1 = v[1].pp[0]; y1 = v[1].pp[1];//v1
	x2 = v[2].pp[0]; y2 = v[2].pp[1];//v2

	//计算三条边的斜率倒数，用于后续插值计算
	if (y1 != y0)
		f01 = (double)(x1 - x0) / (y1 - y0);
	if (y2 != y0)
		f02 = (double)(x2 - x0) / (y2 - y0);
	if (y2 != y1)
		f12 = (double)(x2 - x1) / (y2 - y1);

	if (y0 == y1) //处理三角形v0v1v2
	{
		xLine(pDC, y0, x0, x1, c[0], c[1]);//处理水平线v0v1

		//初始化
		xa = x0; xb = x1;
		for (int i = 0; i < 3; i++)
		{
			Ia[i] = clr[0][i]; //Ia=I0
			Ib[i] = clr[1][i];//Ib=I1
		}
		//计算颜色增量值
		double dIa[3], dIb[3];
		for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
		{
			dIa[i] = (clr[2][i] - clr[0][i]) / (double)(y2 - y0); //dIa=(I2-I0)/(y2-y0)
			dIb[i] = (clr[2][i] - clr[1][i]) / (double)(y2 - y1); //dIb=(I2-I1)/(y2-y1)
		}

		for (long ys = y0 + 1; ys <= y2; ++ys)//逐条处理扫描线ys(ys=y0+1~y2)
		{
			//增量法求xa,xb
			xa += f02; //xa=xa+f02,f02为斜率倒数
			xb += f12;
			for (int i = 0; i < 3; i++)//增量法求Ia,Ib
			{
				Ia[i] += dIa[i];
				Ib[i] += dIb[i];
			}
			xLine(pDC, ys, xa, xb, RGB((int)Ia[0], (int)Ia[1], (int)Ia[2]), RGB((int)Ib[0], (int)Ib[1], (int)Ib[2]));//处理当前扫描线
		}
	}
	else if (y1 == y2)//处理倒三角形v0v1v2
	{
		//参考第一种情况完成这部分内容
		xLine(pDC, y1, x1, x2, c[1], c[2]);//处理水平线v0v1

		//初始化
		xa = x1; xb = x2;
		for (int i = 0; i < 3; i++)
		{
			Ia[i] = clr[1][i]; //Ia=I0
			Ib[i] = clr[2][i];//Ib=I1
		}
		//计算颜色增量值
		double dIa[3], dIb[3];
		for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
		{
			dIa[i] = (clr[0][i] - clr[1][i]) / (double)(y1 - y0); //dIa=(I2-I0)/(y2-y0)
			dIb[i] = (clr[0][i] - clr[2][i]) / (double)(y2 - y0); //dIb=(I2-I1)/(y2-y1)
		}

		for (long ys = y1 - 1; ys >= y0; --ys)//逐条处理扫描线ys(ys=y0+1~y2)
		{
			//增量法求xa,xb
			xa -= f01; //xa=xa+f02,f02为斜率倒数
			xb -= f02;
			for (int i = 0; i < 3; i++)//增量法求Ia,Ib
			{
				Ia[i] += dIa[i];
				Ib[i] += dIb[i];
			}
			xLine(pDC, ys, xa, xb, RGB((int)Ia[0], (int)Ia[1], (int)Ia[2]), RGB((int)Ib[0], (int)Ib[1], (int)Ib[2]));//处理当前扫描线
		}
	}
	else//处理下三角面v0v1vm和上三角形v1vmv2
	{
		//参考第一种情况完成这部分内容
		if (x1 < x2) {
			xLine(pDC, y0, x0, x0, c[0], c[0]);//处理v0

		//初始化
			xa = x0; xb = x0;
			for (int i = 0; i < 3; i++)
			{
				Ia[i] = clr[0][i]; //Ia=I0
				Ib[i] = clr[0][i];//Ib=I0
			}
			//计算颜色增量值
			double dIa[3], dIb[3];
			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dIa[i] = (clr[1][i] - clr[0][i]) / (double)(y1 - y0); //dIa=(I1-I0)/(y1-y0)
				dIb[i] = (clr[2][i] - clr[0][i]) / (double)(y2 - y0); //dIb=(I2-I0)/(y2-y0)
			}

			for (long ys = y0 + 1; ys <= y1; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f01; //xa=xa+f02,f02为斜率倒数
				xb += f02;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					Ia[i] += dIa[i];
					Ib[i] += dIb[i];
				}
				xLine(pDC, ys, xa, xb, RGB((int)Ia[0], (int)Ia[1], (int)Ia[2]), RGB((int)Ib[0], (int)Ib[1], (int)Ib[2]));//处理当前扫描线
			}

			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dIa[i] = (clr[2][i] - clr[1][i]) / (double)(y2 - y1);
				dIb[i] = (clr[2][i] - clr[0][i]) / (double)(y2 - y0);
			}
			xa = x1;
			for (long ys = y1 + 1; ys <= y2; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f12; //xa=xa+f02,f02为斜率倒数
				xb += f02;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					Ia[i] += dIa[i];
					Ib[i] += dIb[i];
				}
				xLine(pDC, ys, xa, xb, RGB((int)Ia[0], (int)Ia[1], (int)Ia[2]), RGB((int)Ib[0], (int)Ib[1], (int)Ib[2]));//处理当前扫描线
			}

		}
		else if (x1 >= x2)
		{
			xLine(pDC, y0, x0, x0, c[0], c[0]);//处理v0
			//AfxMessageBox(_T("a"));
			//初始化
			xa = x0; xb = x0;
			for (int i = 0; i < 3; i++)
			{
				Ia[i] = clr[0][i];
				Ib[i] = clr[0][i];
			}
			//计算颜色增量值
			double dIa[3], dIb[3];
			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dIa[i] = (clr[2][i] - clr[0][i]) / (double)(y2 - y0);
				dIb[i] = (clr[1][i] - clr[0][i]) / (double)(y1 - y0);
			}

			for (long ys = y0 + 1; ys <= y1; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f02; //xa=xa+f02,f02为斜率倒数
				xb += f01;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					Ia[i] += dIa[i];
					Ib[i] += dIb[i];
				}
				xLine(pDC, ys, xa, xb, RGB((int)Ia[0], (int)Ia[1], (int)Ia[2]), RGB((int)Ib[0], (int)Ib[1], (int)Ib[2]));//处理当前扫描线
			}

			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dIa[i] = (clr[2][i] - clr[0][i]) / (double)(y2 - y0);
				dIb[i] = (clr[2][i] - clr[1][i]) / (double)(y2 - y1);
			}
			xb = x1;
			for (long ys = y1 + 1; ys <= y2; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f02; //xa=xa+f02,f02为斜率倒数
				xb += f12;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					Ia[i] += dIa[i];
					Ib[i] += dIb[i];
				}
				xLine(pDC, ys, xa, xb, RGB((int)Ia[0], (int)Ia[1], (int)Ia[2]), RGB((int)Ib[0], (int)Ib[1], (int)Ib[2]));//处理当前扫描线
			}

		}
	}
}

//！！！！！完成以下函数！！！！！
void  CReality::xLine(CDC* pDC, long ys, long xa, long xb, COLORREF Ia, COLORREF Ib)//Gouraud着色中处理一条扫描线
{ //ys-当前扫描线;xa与xb--扫描线起止点x坐标;Ia与Ib--a,b两点的颜色值

	if (xa > xb) //交换顺序
	{
		long xc = xa; xa = xb; xb = xc;
		COLORREF tc = Ia; Ia = Ib; Ib = tc;
	}

	pDC->SetPixel(xa, ys, Ia);//绘制起始插值点(xa,ys)
	if (xa == xb) return;

	double dx = double(xb - xa);
	double dr, dg, db; //RGB三个分量的增量值
	dr = GetRValue(Ib) - GetRValue(Ia);
	dg = GetGValue(Ib) - GetGValue(Ia);
	db = GetBValue(Ib) - GetBValue(Ia);
	double delta[3] = { dr / dx,dg / dx,db / dx };//计算增量(Ib-Ia)/(xb-xa)

	double Ic[3] = { GetRValue(Ia),GetGValue(Ia),GetBValue(Ia) };//初始化插值点c的颜色值Ic=Ia
	for (long xc = xa + 1; xc <= xb; ++xc)//从左往右依次计算x扫描线上的像素颜色值
	{
		//增量法计算下一个点的颜色值
		Ic[0] += delta[0]; //更新r分量
		Ic[1] += delta[1]; //更新g分量
		Ic[2] += delta[2]; //更新b分量
		pDC->SetPixel(xc, ys, RGB((int)Ic[0], (int)Ic[1], (int)Ic[2]));//绘制插值点c
	}
}



void CReality::PhongShading(CDC* pDC)//Phong着色明暗处理方法
{
	CPoint proj;//顶点的投影
	for (int i = 0; i < m_SurfaceList.GetSize(); i++)//循环三角面列表
			//for (int i=1501;i<1502;i++)//循环三角面列表
	{
		TriSurface surface = (TriSurface)m_SurfaceList.GetAt(i);//获取物体表面三角面
		for (int j = 0; j < 3; j++)
		{
			proj = Projection(surface.v[j]); //计算三个顶点的投影
			surface.v[j].pp[0] = proj.x;
			surface.v[j].pp[1] = proj.y;
		}

		sort(surface.v);//对三个顶点进行排序

		NInterpolate(pDC, surface.no, surface.v);//三角形内部法向插值
	}
}

//！！！！！完成以下函数！！！！！
void CReality::NInterpolate(CDC* pDC, int no, Point3D v[])//在三角面内进行法向量插值
{
	long x0, x1, x2, y0, y1, y2;//三个顶点的投影坐标
	double xa, xb; //插值点的x坐标
	double f01, f02, f12;//三条直线斜率的倒数

	COLORREF c[3];//三个顶点的颜色值
	vec3d n[3];//三个顶点的法向
	vec3d na, nb;//插值点的法向量

	//获取三个顶点的投影坐标
	x0 = v[0].pp[0]; y0 = v[0].pp[1];//v0
	x1 = v[1].pp[0]; y1 = v[1].pp[1];//v1
	x2 = v[2].pp[0]; y2 = v[2].pp[1];//v2

	for (int i = 0; i < 3; i++)//获取三个顶点的法向量
		for (int j = 0; j < 3; j++)
			n[i][j] = v[i].normal[j];

	for (int i = 0; i < 3; i++)//计算三个顶点的颜色值
	{
		c[i] = PhongValue(no, n[i]);
		pDC->SetPixel(v[i].pp[0], v[i].pp[1], c[i]);//绘制三个顶点vi，i=0~2
	}

	//计算三条边的斜率倒数
	if (y1 != y0)
		f01 = (double)(x1 - x0) / (y1 - y0);
	if (y2 != y0)
		f02 = (double)(x2 - x0) / (y2 - y0);
	if (y2 != y1)
		f12 = (double)(x2 - x1) / (y2 - y1);

	if (y0 == y1) //处理三角形v0v1v2
	{
		//处理情况1
		xLine(pDC, no, y0, x0, x1, n[0], n[1]);//处理水平线v0v1

		//初始化
		xa = x0; xb = x1;

		for (int i = 0; i < 3; i++)
		{
			na[i] = n[0][i]; //na=n0
			nb[i] = n[1][i];//nb=n1
		}
		//计算颜色增量值
		double dNa[3], dNb[3];
		for (int i = 0; i < 3; i++) //分别计算na,nb三个分量的增量
		{
			dNa[i] = (n[2][i] - n[0][i]) / (double)(y2 - y0); //dNa=(n2-n0)/(y2-y0)
			dNb[i] = (n[2][i] - n[1][i]) / (double)(y2 - y1); //dNb=(n2-n1)/(y2-y1)
		}

		for (long ys = y0 + 1; ys <= y2; ++ys)//逐条处理扫描线ys(ys=y0+1~y2)
		{
			//增量法求xa,xb
			xa += f02; //xa=xa+f02,f02为斜率倒数
			xb += f12;
			for (int i = 0; i < 3; i++)//增量法求Ia,Ib
			{
				na[i] += dNa[i];
				nb[i] += dNb[i];
			}
			xLine(pDC, no, ys, xa, xb, na, nb);//处理当前扫描线
		}
	}
	else if (y1 == y2)//处理倒三角形v0v1v2
	{
		//处理情况2
		xLine(pDC, no, y1, x1, x2, n[1], n[2]);//处理水平线v0v1

		//初始化
		xa = x1; xb = x2;
		for (int i = 0; i < 3; i++)
		{
			na[i] = n[1][i]; //Ia=I0
			nb[i] = n[2][i];//Ib=I1
		}
		//计算颜色增量值
		double dNa[3], dNb[3];
		for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
		{
			dNa[i] = (n[0][i] - n[1][i]) / (double)(y1 - y0); //dIa=(I2-I0)/(y2-y0)
			dNb[i] = (n[0][i] - n[2][i]) / (double)(y2 - y0); //dIb=(I2-I1)/(y2-y1)
		}

		for (long ys = y1 - 1; ys >= y0; --ys)//逐条处理扫描线ys(ys=y0+1~y2)
		{
			//增量法求xa,xb
			xa -= f01; //xa=xa+f02,f02为斜率倒数
			xb -= f02;
			for (int i = 0; i < 3; i++)//增量法求Ia,Ib
			{
				na[i] += dNa[i];
				nb[i] += dNb[i];
			}
			xLine(pDC, no, ys, xa, xb, na, nb);//处理当前扫描线
		}
	}
	else//处理下三角面v0v1vm和上三角形v1vmv2
	{
		//处理情况3
		if (x1 < x2) {
			xLine(pDC, no, y0, x0, x0, n[0], n[0]);//处理v0

			//初始化
			xa = x0; xb = x0;
			for (int i = 0; i < 3; i++)
			{
				na[i] = n[0][i]; //Ia=I0
				nb[i] = n[0][i];//Ib=I0
			}
			//计算颜色增量值
			double dNa[3], dNb[3];
			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dNa[i] = (n[1][i] - n[0][i]) / (double)(y1 - y0); //dIa=(I1-I0)/(y1-y0)
				dNb[i] = (n[2][i] - n[0][i]) / (double)(y2 - y0); //dIb=(I2-I0)/(y2-y0)
			}

			for (long ys = y0 + 1; ys <= y1; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f01; //xa=xa+f02,f02为斜率倒数
				xb += f02;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					na[i] += dNa[i];
					nb[i] += dNb[i];
				}
				xLine(pDC, no, ys, xa, xb, na, nb);//处理当前扫描线
			}

			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dNa[i] = (n[2][i] - n[1][i]) / (double)(y2 - y1);
				dNb[i] = (n[2][i] - n[0][i]) / (double)(y2 - y0);
			}
			xa = x1;
			for (long ys = y1 + 1; ys <= y2; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f12; //xa=xa+f02,f02为斜率倒数
				xb += f02;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					na[i] += dNa[i];
					nb[i] += dNb[i];
				}
				xLine(pDC, no, ys, xa, xb, na, nb);//处理当前扫描线
			}

		}
		else if (x1 >= x2)
		{
			xLine(pDC, no, y0, x0, x0, n[0], n[0]);//处理v0
			//AfxMessageBox(_T("a"));
			//初始化
			xa = x0; xb = x0;
			for (int i = 0; i < 3; i++)
			{
				na[i] = n[0][i];
				nb[i] = n[0][i];
			}
			//计算颜色增量值
			double dNa[3], dNb[3];
			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dNa[i] = (n[2][i] - n[0][i]) / (double)(y2 - y0);
				dNb[i] = (n[1][i] - n[0][i]) / (double)(y1 - y0);
			}

			for (long ys = y0 + 1; ys <= y1; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f02; //xa=xa+f02,f02为斜率倒数
				xb += f01;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					na[i] += dNa[i];
					nb[i] += dNb[i];
				}
				xLine(pDC, no, ys, xa, xb, na, nb);//处理当前扫描线
			}

			for (int i = 0; i < 3; i++) //分别计算rgb三个分量的增量
			{
				dNa[i] = (n[2][i] - n[0][i]) / (double)(y2 - y0);
				dNb[i] = (n[2][i] - n[1][i]) / (double)(y2 - y1);
			}
			xb = x1;
			for (long ys = y1 + 1; ys <= y2; ++ys)//逐条处理扫描线ys(ys=y0+1~y1)
			{
				//增量法求xa,xb
				xa += f02; //xa=xa+f02,f02为斜率倒数
				xb += f12;
				for (int i = 0; i < 3; i++)//增量法求Ia,Ib
				{
					na[i] += dNa[i];
					nb[i] += dNb[i];
				}
				xLine(pDC, no, ys, xa, xb, na, nb);//处理当前扫描线
			}

		}
	}
}

//！！！！！完成以下函数！！！！！
void CReality::xLine(CDC* pDC, int no, long ys, double xa, double xb, vec3d& na, vec3d& nb)//Phong着色中处理一条扫描线
{
	if (abs(xa - xb) < 1e-6) return;
	if (xa > xb) //交换顺序
	{
		double xc = xa; xa = xb; xb = xc;
		vec3d nc;
		vecCopy(nc, na);
		vecCopy(na, nb);
		vecCopy(nb, nc);
	}
	COLORREF c = PhongValue(no, na);
	pDC->SetPixel((int)xa, ys, c);

	double dx = xb - xa;
	dx = 1.0 / dx;
	vec3d dn; //法向增量值
	vecCopy(dn, nb);//dn=nb
	vecSub(dn, na);//dn=(nb-na)
	vecMul(dx, dn);//增量值dn=(nb-na)/(xb-xa)

	vec3d nc;
	vecCopy(nc, na);
	for (long xc = xa + 1; xc <= xb; xc++)
	{
		//增量法计算下一个点的法向
		//?;//nc=nc+dn
		nc[0] += dn[0];
		nc[1] += dn[1];
		nc[2] += dn[2];
		c = PhongValue(no, nc);
		pDC->SetPixel(xc, ys, c);
	}
}

void CReality::FlatShading(CDC* pDC,COLORREF color)
{
	int no = 0;
	double kra, kga, kba;//物体表面三颜色分量的泛光反射率
	double krd, kgd, kbd;//物体表面三颜色分量的漫反射率
	double krs, kgs, kbs;//物体表面的三颜色分量的镜面反射率

	int n;//镜面高光指数
	vec3d hn;//理想镜面法向量
	double cosnl;//物体表面单位法向量与入射光单位向量间夹角的余弦值
	double cosnh;//物体表面单位法向量与理想镜面法向量夹角的余弦值
	double ird, igd, ibd;//物体表面三角面反射的三颜色光强度

	vec3d lv;//入射光单位向量

	COLORREF c;
	CPoint p[3];
	int r, g,b;
	for (int i = 0; i < m_SurfaceList.GetSize(); i++)//循环三角面列表
			//for (int i=1501;i<1502;i++)//循环三角面列表
	{
		TriSurface surface = (TriSurface)m_SurfaceList.GetAt(i);//获取物体表面三角面

		if (no != surface.no)//获取当前物体的光照参数
		{
			no = surface.no;
			Param param = (Param)m_ParamList.GetAt(no - 1);
			kra = param.kra; kga = param.kga; kba = param.kba; //获取泛光反射系数//环境光
			krd = param.krd; kgd = param.kgd; kbd = param.kbd;//获取漫反射系数
			krs = param.krs; kgs = param.kgs; kbs = param.kbs;//?;?;?;//镜面反射系数
			n = param.n;//高光指数
		}
		/*i*d系数是系统环境光系数*/
		//计算物体表面三角面反射的三颜色光强度
		ird = ira * kra;//泛光分量
		igd = iga * kga;
		ibd = iba * kba;
		for (int j = 0; j < m_LightList.GetSize(); j++)//循环光源列表
		{
			LightParam light = (LightParam)m_LightList.GetAt(j);//获取第i个光源参数
			lv[0] = light.xn; //入射光向量lv
			lv[1] = light.yn;
			lv[2] = light.zn;
			cosnl = GetVectorPM(surface.normal, lv);//计算物体表面单位法向量与入射光单位向量间夹角的余弦值
			for (int k = 0; k < 3; k++)//计算理想镜面法向量
				hn[k] = (lv[k] + vn[k]) / 2;
			cosnh = GetVectorPM(surface.normal, hn);//计算物体表面单位法向量与理想镜面法向量夹角的余弦值
			cosnh = pow(cosnh, n);//计算cosnh的n次幂
			//累加计算物体表面在多个光源照射下的三颜色分量光强度
			ird = ird + light.f * (krd * light.irl * cosnl + krs * light.irl * cosnh);//叠加漫反射光强和镜面反射光强度
			igd = igd + light.f * (kgd * light.igl * cosnl + kgs * light.igl * cosnh);
			ibd = ibd + light.f * (kbd * light.ibl * cosnl + kbs * light.ibl * cosnh);
		}
		r=GetRValue(color);
		g=GetGValue(color);
		b=GetBValue(color);
		r+=ird ;
		g+=igd ;
		b+=ibd ;

		if (r < 0) r = 0; if (r > 255) r = 255;
		if (g < 0) g = 0; if (g > 255) g = 255;
		if (b < 0) b = 0; if (b > 255) b = 255;

		c = RGB(r, g, b);
		for (int i = 0; i < 3; i++)
			p[i] = Projection(surface.v[i]);
		CPen pen(PS_SOLID, 1, c);
		CBrush brush(c);
		pDC->SelectObject(&pen);
		pDC->SelectObject(&brush);
		pDC->Polygon(p, 3);
		brush.DeleteObject();
		pen.DeleteObject();
	}
}

/////////////////向量操作/////////////////////////////////

double CReality::GetVectorPM(vec3d n1, vec3d n2)//计算两个向量的夹角余弦值
{
	double d1 = n1[0] * n2[0] + n1[1] * n2[1] + n1[2] * n2[2];//n1.n2
	double d2 = sqrt(n1[0] * n1[0] + n1[1] * n1[1] + n1[2] * n1[2]);// ||n1||
	d2 *= sqrt(n2[0] * n2[0] + n2[1] * n2[1] + n2[2] * n2[2]);// ||n2||
	return(d1 / d2);//(n1.n2)/(||n1||*||n2||)
}
void CReality::vecCopy(vec3d& vt, vec3d vs)//vt=vs
{
	for (int i = 0; i < 3; i++)
		vt[i] = vs[i];
}
void CReality::vecPlus(vec3d& va, vec3d vb)//va=va+vb
{
	for (int i = 0; i < 3; i++)
		va[i] += vb[i];
}
void CReality::vecSub(vec3d& va, vec3d vb)//va=va-vb
{
	for (int i = 0; i < 3; i++)
		va[i] -= vb[i];
}
void CReality::vecMul(double k, vec3d& va)//va=k*va
{
	for (int i = 0; i < 3; i++)
		va[i] *= k;
}



