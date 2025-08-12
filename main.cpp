#include <bits/stdc++.h>
#include <Boota/BMP/BMP.h>
using namespace std;

struct Point
{
    double x,y,z;
    Point() {}
    Point(double x,double y,double z):x(x),y(y),z(z) {}
};

double distanceEuclidean(Point p1,Point p2)
{
    return sqrt((p1.x-p2.x)*(p1.x-p2.x)+(p1.y-p2.y)*(p1.y-p2.y)+(p1.z-p2.z)*(p1.z-p2.z));
}

vector<vector<pair<Point,Point>>> calculateCluster(vector<pair<Point,Point>> points,vector<Point> centroids)
{
    vector<vector<pair<Point,Point>>> cluster(centroids.size());
    for (auto p : points)
    {
        double minDistance=DBL_MAX;
        int index=0;
        for (int i=0;i<centroids.size();i++)
        {
            double curDistance=distanceEuclidean(p.first,centroids[i]);
            if (curDistance<minDistance)
            {
                minDistance=curDistance;
                index=i;
            }
        }
        cluster[index].push_back(p);
    }
    return cluster;
}

vector<Point> calculateNewCentroids(vector<vector<pair<Point,Point>>> cluster)
{
    vector<Point> centroids(cluster.size());
    for (int i=0;i<centroids.size();i++)
    {
        Point meanPoint={0,0,0};
        for (int j=0;j<cluster[i].size();j++)
        {
            meanPoint.x+=cluster[i][j].first.x;
            meanPoint.y+=cluster[i][j].first.y;
            meanPoint.z+=cluster[i][j].first.z;
        }
        if (cluster[i].size()!=0)
        {
            meanPoint.x/=cluster[i].size();
            meanPoint.y/=cluster[i].size();
            meanPoint.z/=cluster[i].size();
        }
        centroids[i]=meanPoint;
    }
    return centroids;
}

bool clustersAreDifferent(vector<vector<pair<Point,Point>>> cluster1,vector<vector<pair<Point,Point>>> cluster2)
{
    if (cluster1.size()!=cluster2.size()) return true;
    for (int i=0;i<cluster1.size();i++)
    {
        if (cluster1[i].size()!=cluster2[i].size()) return true;
        for (int j=0;j<cluster1[i].size();j++)
            if (cluster1[i][j].first.x!=cluster2[i][j].first.x || cluster1[i][j].first.y!=cluster2[i][j].first.y) return true;
    }
    return false;
}

int main()
{
    BMP input("sonic3.bmp");
    int clusterCount;
    cin>>clusterCount;
    vector<Point> centroids(clusterCount);
    for (int i=0;i<clusterCount;i++)
    {
        centroids[i].x=rand()%256;
        centroids[i].y=rand()%256;
        centroids[i].z=rand()%256;
    }
    vector<pair<Point,Point>> points;
    for (int i=0;i<input.bmpInfoHeader.height;i++)
    {
        for (int j=0;j<input.bmpInfoHeader.width;j++)
        {
            Pixel pixel=input.getPixel(j,i);
            Point p={pixel.red,pixel.green,pixel.blue};
            points.push_back({p,{j,i,0}});
        }
    }

    vector<vector<pair<Point,Point>>> oldCluster=calculateCluster(points,centroids);
    centroids=calculateNewCentroids(oldCluster);
    vector<vector<pair<Point,Point>>> newCluster=calculateCluster(points,centroids);
    while (clustersAreDifferent(oldCluster,newCluster))
    {
        oldCluster=newCluster;
        centroids=calculateNewCentroids(oldCluster);
        newCluster=calculateCluster(points,centroids);
    }

    BMP output(input.bmpInfoHeader.width,input.bmpInfoHeader.height,false);
    for (int i=0;i<clusterCount;i++)
        for (auto p : newCluster[i])
            output.setPixel(p.second.x,p.second.y,Pixel(centroids[i].x,centroids[i].y,centroids[i].z));
    output.write("result10.bmp");
    return 0;
}
