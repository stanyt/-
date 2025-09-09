#include <afxtempl.h>


typedef double vec3d[3];
typedef long projection[2];//投影点坐标

struct Point3D{ //定义顶点
	vec3d pos; //顶点坐标
	vec3d normal;//顶点的法向量
	projection pp;//投影点坐标
};

struct TriSurface{  //定义三角面
	int no;//所属物体序号
	Point3D v[3];//三角面的三个顶点
	vec3d normal;//三角面的法向量
};
//物体光照参数
struct Param{
	double krd;//物体表面红色光漫反射率
	double kgd;//物体表面绿色光漫反射率
	double kbd;//物体表面蓝色光漫反射率
	double kra;//物体表面红色光泛光反射率
	double kga;//物体表面绿色光泛光反射率
	double kba;//物体表面蓝色光泛光反射率
	double krs;//物体表面红色光镜面反射率
	double kgs;//物体表面绿色光镜面反射率
	double kbs;//物体表面蓝光镜面反射率
	int n;//物体表面镜面高光指数
};

//光源参数
struct LightParam{
	double m_distance;//光源距离
	double c1;//距离衰减系数c1
	double c2;//距离衰减系数c2
	double c3;//距离衰减系数c3
	double irl;//入射光红颜色分量强度
	double igl;//入射光绿颜色分量强度
	double ibl;//入射光蓝颜色分量强度
	double xn,yn,zn;//入射单位方向向量
	double f;//距离衰减
};


class CObject3D
{
	public:
	//球体表面三角剖分后得到的三角面列表
	CArray<TriSurface,TriSurface> m_SurfaceList;
	Param m_Param;//球体表面光照参数
	Point3D p3d[101][101];//球体表面参数点数组
	int countx,county;//生成的参数点在经度和纬度上的数量
	double bx,by,bz;//圆心坐标
public:
	//创建指定球心和半径的球体
	CObject3D(){};
	void CreateBall(double x0, double y0, double z0, double r);
	void SetSurfaceList();//对球体表面进行三角剖分
	void SetFVector(TriSurface* surface);//设置三角面的法向量
	void SetParam(Param param);//设置球体表面光照参数
};