#include "stdafx.h"
#include "Object3D.h"
#include "math.h"

//创建一个球体
void CObject3D::CreateBall(double x0, double y0, double z0, double r)
{
	int i=0,j;
	double pi = 3.1415926;
	bx = x0;by = y0;bz = z0;
	for (double u = -pi/2;u<pi/2+pi/32;u=u+pi/32)
	{
		j = 0;
		for (double v = 0;v<2*pi-pi/32;v=v+pi/32)
		{
			p3d[i][j].pos[0] = x0 + r * cos(u) * cos(v);
			p3d[i][j].pos[1] = y0 + r * cos(u) * sin(v);
			p3d[i][j].pos[2] = z0 + r * sin(u);
			//计算该点的单位法向量
			double d = sqrt((p3d[i][j].pos[0] - x0)*(p3d[i][j].pos[0] - x0) + (p3d[i][j].pos[1] - y0)*(p3d[i][j].pos[1] - y0)+ (p3d[i][j].pos[2] - z0)*(p3d[i][j].pos[2] - z0));

			p3d[i][j].normal[0] = (p3d[i][j].pos[0] - x0) / d;
			p3d[i][j].normal[1] = (p3d[i][j].pos[1] - y0) / d;
			p3d[i][j].normal[2] = (p3d[i][j].pos[2] - z0) / d;
			j++;
		}
		i++;
	}
	countx = i;
	county = j;
	SetSurfaceList();
}


//球体表面进行三角剖分
void CObject3D::SetSurfaceList()
{
	for (int i=0;i<countx-1;i++)
	{
		for (int j=0;j<county;j++)
		{
			TriSurface surface1;
			surface1.v[0] = p3d[i][j];
			surface1.v[1] = p3d[(i+1)%countx][(j+1)%county];
			surface1.v[2]= p3d[(i+1)%countx][j];
			SetFVector(&surface1);
			m_SurfaceList.Add(surface1);
			TriSurface surface2;
			surface2.v[0] = p3d[i][j];
			surface2.v[1] = p3d[i][(j+1)%county];
			surface2.v[2] = p3d[(i+1)%countx][(j+1)%county];
			SetFVector(&surface2);
			m_SurfaceList.Add(surface2);
		}
	}
}

//计算三角面的法向量
void CObject3D::SetFVector(TriSurface* surface)
{
	double u[3],v[3];
	for(int i=0;i<3;i++)
	{
		u[i]=surface->v[1].pos[i]-surface->v[0].pos[i];
		v[i]=surface->v[2].pos[i]-surface->v[0].pos[i];
	}

	double d = sqrt((u[1] * v[2] - v[1] * u[2]) * (u[1] * v[2] - v[1] * u[2]) + 
		(u[2] * v[0] - v[2] * u[0]) * (u[2] * v[0] - v[2] * u[0]) + 
		(u[0] * v[1] - v[0] * u[1]) * (u[0] * v[1] - v[0] * u[1]));
	surface->normal[0] = (u[1] * v[2] - v[1] * u[2]) / d;
	surface->normal[1] = (u[2] * v[0] - v[2] * u[0]) / d;
	surface->normal[2] = (u[0] * v[1] - v[0] * u[1]) / d;
}
//设置光照参数
void CObject3D::SetParam(Param param)
{
	m_Param.kra = param.kra;
	m_Param.kga = param.kga;
	m_Param.kba = param.kba;
	m_Param.krd = param.krd;
	m_Param.kgd = param.kgd;
	m_Param.kbd = param.kbd;
	m_Param.krs = param.krs;
	m_Param.kgs = param.kgs;
	m_Param.kbs = param.kbs;
	m_Param.n = param.n;
}
