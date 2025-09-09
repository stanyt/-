#include <afxtempl.h>
#include <afxwin.h>
#include "Object3D.h"

class CReality
{
public:
	int m_count;//景物数量
	vec3d vn;//视点向量
	double ira;//泛光中红色光分量的强度
	double iga;//泛光中绿色光分量的强度
	double iba;//泛光中蓝色光分量的强度
	CArray<TriSurface,TriSurface> m_SurfaceList;//景物表面三角面列表
	CArray<Param,Param> m_ParamList;//景物表面参数列表
	CArray<LightParam,LightParam> m_LightList;//光源参数列表
	
public:
	CReality();
	void AddObject3D(CObject3D* pObject);//添加景物
	void AddLight(LightParam lightParam);//添加光源
	void SetIA(double r, double g, double b);//设置泛光强度
	CPoint Projection(Point3D point3d);//计算投影点
	void Clear();//清除当前景物和光源

	void Lambert(CDC* pDC);//Lambert漫反射光照模型实现函数
	void Phong(CDC *pDC);//Phong光照模型
	COLORREF PhongValue(int no, vec3d normal);//计算指定向量点的Phong光照颜色

	void GouraudShading(CDC* pDC);//Gouraud着色明暗处理方法
	void xLine(CDC *pDC,long ys,long xa,long xb,COLORREF ca,COLORREF cb);//Gouraud着色中处理一条扫描线
	void sort(Point3D v[]);//按照三个顶点y坐标递增排序
	void interchange(Point3D& v1,Point3D& v2);//交换两个顶点的信息
	void CInterpolate(CDC *pDC,int no,Point3D v[]);//在三角面内进行颜色插值

	void PhongShading(CDC* pDC);//Phong着色明暗处理方法
	void NInterpolate(CDC *pDC,int no,Point3D v[]);//在三角面内进行法向量插值
	void xLine(CDC *pDC,int no,long ys,double xa,double xb,vec3d& na,vec3d& nb);//Phong着色中处理一条扫描线

	void FlatShading(CDC* pDC, COLORREF color);//Flat着色明暗处理方法

	//3D向量操作
	double GetVectorPM(vec3d n1, vec3d n2);//计算两个向量的夹角余弦值
	void vecCopy(vec3d& vt,vec3d vs);//vt=vs
	void vecPlus(vec3d& va,vec3d vb); //va=va+vb
	void vecSub(vec3d& va,vec3d vb);//va=va-vb
	void vecMul(double k,vec3d& va); //va=k*va
};