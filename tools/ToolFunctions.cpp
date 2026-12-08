#include <QColor>
#include <QImage>
#include <QPainter>
#include "ToolFunctions.h"
#include <iostream>
#include <stack>

#include <math.h> //yuck

// is pixel in bounds
// is area (circle) in bounds
// is area (box) in bounds
// is area (formless) in bounds
//
// is color (safe)
// set color (safe)
//
//
// !!! add const to all reading img->bits() ->constBits()
//
//


bool isInBounds(int width, int height, int x, int y){
    return (x<width && x>=0 && y<height && y>=0);
}

bool isInBounds(layer& targetLayer, int x, int y){
    return isInBounds(targetLayer.img.width(), targetLayer.img.height(), x, y);
}



bool isAreaInBounds(int width, int height, int x, int y, int radius){
    return (x+radius<width && x-radius>=0 && y+radius<height && y-radius>=0);
}

bool isAreaInBounds(layer& targetLayer, int x, int y, int radius){
    return isAreaInBounds(targetLayer.img.width(), targetLayer.img.height(), x, y, radius);
}

bool isAreaInBounds(int width, int height, int x, int y, int boxWidth, int boxHeight){
    return (x+(boxWidth/2.0)<width && x-(boxWidth/2.0)>=0 && y+(boxHeight/2.0)<height && y-(boxHeight/2.0)>=0);
}

bool isAreaInBounds(layer& targetLayer, int x, int y, int boxWidth, int boxHeight){
    return isAreaInBounds(targetLayer.img.width(), targetLayer.img.height(), x, y, boxWidth, boxHeight);
}

bool isAreaInBounds(int width, int height, int x, int y, int left, int right, int up, int down){
    return (x+right<width && x-left>=0 && y-up>=0 && y+down<height);
}

bool isAreaInBounds(layer& targetLayer, int x, int y, int left, int right, int up, int down){
    return isAreaInBounds(targetLayer.img.width(), targetLayer.img.height(), x, y, left, right, up, down);
}



void setColor(QColor color, unsigned char* ptr, int width, int x, int y){
    ptr[width*4*y + 4*x + 0] = color.blue();
    ptr[width*4*y + 4*x + 1] = color.green();
    ptr[width*4*y + 4*x + 2] = color.red();
    ptr[width*4*y + 4*x + 3] = color.alpha();
}

void setColor(QColor color, layer& targetLayer, int x, int y){
    setColor(color, targetLayer.img.bits(), targetLayer.img.width(), x, y);
}

void safeSetColor(QColor color, layer& targetLayer, int x, int y){
    if(!isInBounds(targetLayer, x, y))return;
    setColor(color, targetLayer, x, y);
}

void safeSetColor(QColor color, unsigned char* ptr, int width, int height, int x, int y){
    if(!isInBounds(width, height, x, y))return;
    setColor(color, ptr, width, x, y);
}

void safeSetColor(QColor color, unsigned char* ptr, int width, int height, int colorPosition){
    int x = colorPosition%width;
    int y = colorPosition/width;
    if(!isInBounds(width, height, x, y))return;
    setColor(color, ptr, width, x, y);
}



bool isColor(unsigned char* ptr, QColor color, int width, int x, int y){
    if(ptr[x*4+width*y*4+0]!=color.red())return false;
    if(ptr[x*4+width*y*4+1]!=color.green())return false;
    if(ptr[x*4+width*y*4+2]!=color.blue())return false;
    if(ptr[x*4+width*y*4+3]!=color.alpha())return false;
    return true;
}

bool isColor(layer& targetLayer, QColor color, int x, int y){
    return isColor(targetLayer.img.bits(), color, targetLayer.img.width(), x, y);
}

bool safeIsColor(layer& targetLayer, QColor color, int x, int y){
    if(!isInBounds(targetLayer, x, y))return false;
    return isColor(targetLayer, color, x, y);
}

bool safeIsColor(unsigned char* ptr, QColor color, int width, int height, int x, int y){
    if(!isInBounds(width, height, x, y))return false;
    return isColor(ptr, color, width, x, y);
}

QColor getColor(unsigned char* ptr, int width, int x, int y){
    return QColor(ptr[x*4+width*y*4+0], ptr[x*4+width*y*4+1], ptr[x*4+width*y*4+2], ptr[x*4+width*y*4+3]);
}

QColor getColor(layer& targetLayer, int x, int y){
    return getColor(targetLayer.img.bits(), targetLayer.img.width(), x, y);
}

QColor safeGetColor(unsigned char* ptr, int width, int height, int x, int y){
    if(isInBounds(width, height, x, y)) return getColor(ptr, width, x, y);
    return QColor(0,0,0,0);
}

QColor safeGetColor(layer& targetLayer, int x, int y){
    return safeGetColor(targetLayer.img.bits(), targetLayer.img.width(), targetLayer.img.height(), x, y);
}


/// CONSTRUCTION ZONE!!! MUCHO GUSTO!!!
/// THERE IS ONLY ONE THING YOU SHOULD KNOW!!!
/// IN THE END IT DOESN'T EVEN MATTER!!!

void stamp(unsigned char* ptr, int width, QColor color, int radius, int cx, int cy){
    for (int y = -radius; y <= radius; y++) for (int x = -radius; x <= radius; x++) if (x*x + y*y <= radius*radius) setColor(color, ptr, width, x+cx, y+cy);
}

void stamp(layer& targetLayer, QColor color, int radius, int cx, int cy){
    for (int y = -radius; y <= radius; y++)for (int x = -radius; x <= radius; x++)if (x*x + y*y <= radius*radius)setColor(color, targetLayer, x+cx, y+cy);
}

void safeStamp(layer& targetLayer, QColor color, int radius, int cx, int cy){
    if(isAreaInBounds(targetLayer, cx, cy, radius))stamp(targetLayer, color, radius, cx, cy);
    else for(int y=-radius;y<=radius;y++)for(int x=-radius;x<=radius;x++)if(x*x+y*y<=radius*radius)safeSetColor(color,targetLayer,x+cx,y+cy);
}

void safeStamp(unsigned char* ptr, int width, int height, QColor color, int radius, int cx, int cy){
    if(isAreaInBounds(width, height, cx, cy, radius))stamp(ptr, width, color, radius, cx, cy);
    else for(int y=-radius;y<=radius;y++)for(int x=-radius;x<=radius;x++)if(x*x+y*y<=radius*radius)safeSetColor(color, ptr, width, height, x+cx, y+cy);
}


void drawLineBetween(unsigned char* ptr, int width, int height, QColor color, int radius, int sx, int sy, int ex, int ey){
    double a = (ex==sx) ? 0 : (ey-sy)/double(ex-sx);
    double b = ey - ex*a;

    LINETYPE lineType;
    if(sx == ex && sy == ey)lineType = LINETYPE::POINT;
    else if(sx == ex)       lineType = LINETYPE::VERTICAL;
    else if(sy == ey)       lineType = LINETYPE::HORIZONTAL;
    else                    lineType = a*a <= 1 ? LINETYPE::FLAT : LINETYPE::STEEP;

    int xIterator = sx;
    int yIterator = sy;

    switch(lineType){
    case(LINETYPE::POINT):
        safeStamp(ptr, width, height, color, radius, sx, sy);

        break;
    case(LINETYPE::VERTICAL):
        if(sy < ey) for(;yIterator<ey;yIterator++)stamp(ptr, width, color, radius, sx, yIterator);
        else for(;yIterator>sy;yIterator--)stamp(ptr, width, color, radius, sx, yIterator);
        break;
    case(LINETYPE::HORIZONTAL):
        if(sx < ex) for(;xIterator<ex;xIterator++)stamp(ptr, width, color, radius, xIterator, sy);
        else for(;xIterator>ex;xIterator--)stamp(ptr, width, color, radius, xIterator, sy);
        break;
    case(LINETYPE::FLAT):
        if(sx < ex) for(;xIterator<ex;xIterator++)stamp(ptr, width, color, radius, xIterator, valueForArgument(a, b, xIterator));
        else for(;xIterator>ex;xIterator--)stamp(ptr, width, color, radius, xIterator, valueForArgument(a, b, xIterator));
        break;
    case(LINETYPE::STEEP):
        if(sy < ey) for(;yIterator<ey;yIterator++)stamp(ptr, width, color, radius, argumentForValue(a, b, yIterator), yIterator);
        else for(;yIterator>ey;yIterator--)stamp(ptr, width, color, radius, argumentForValue(a, b, yIterator), yIterator);
        break;
    default:
        return;
    }
}

void drawLineBetween(layer& targetLayer, QColor color, int radius, int sx, int sy, int ex, int ey){
    drawLineBetween(targetLayer.img.bits(), targetLayer.img.width(), targetLayer.img.height(), color, radius, sx, sy, ex, ey);
}

void safeDrawLineBetween(unsigned char* ptr, int width, int height, QColor color, int radius, int sx, int sy, int ex, int ey){
    double a = (ex==sx) ? 0 : (ey-sy)/double(ex-sx);
    double b = ey - ex*a;

    LINETYPE lineType;
    if(sx == ex && sy == ey)lineType = LINETYPE::POINT;
    else if(sx == ex)       lineType = LINETYPE::VERTICAL;
    else if(sy == ey)       lineType = LINETYPE::HORIZONTAL;
    else                    lineType = a*a <= 1 ? LINETYPE::FLAT : LINETYPE::STEEP;//abs !!

    int xIterator = sx;
    int yIterator = sy;
    switch(lineType){
    case(LINETYPE::POINT):
        safeStamp(ptr, width, height, color, radius, sx, sy);

        break;
    case(LINETYPE::VERTICAL):
        if(sy < ey) for(;yIterator<ey;yIterator++)safeStamp(ptr, width, height, color, radius, sx, yIterator);
        else for(;yIterator>ey;yIterator--)safeStamp(ptr, width, height, color, radius, sx, yIterator);
        break;
    case(LINETYPE::HORIZONTAL):
        if(sx < ex) for(;xIterator<ex;xIterator++)safeStamp(ptr, width, height, color, radius, xIterator, sy);
        else for(;xIterator>ex;xIterator--)safeStamp(ptr, width, height, color, radius, xIterator, sy);
        break;
    case(LINETYPE::FLAT):
        if(sx < ex) for(;xIterator<ex;xIterator++) safeStamp(ptr, width, height, color, radius, xIterator, valueForArgument(a, b, xIterator));
        else for(;xIterator>ex;xIterator--)safeStamp(ptr, width, height, color, radius, xIterator, valueForArgument(a, b, xIterator));
        break;
    case(LINETYPE::STEEP):
        if(sy < ey) for(;yIterator<ey;yIterator++)safeStamp(ptr, width, height, color, radius, argumentForValue(a, b, yIterator), yIterator);
        else for(;yIterator>ey;yIterator--)safeStamp(ptr, width, height, color, radius, argumentForValue(a, b, yIterator), yIterator);
        break;
    default:
        return;
    }
}

void safeDrawLineBetween(layer& targetLayer, QColor color, int radius, int sx, int sy, int ex, int ey){
    safeDrawLineBetween(targetLayer.img.bits(), targetLayer.img.width(), targetLayer.img.height(), color, radius, sx, sy, ex, ey);
}



double valueForArgument(double a, double b, int x){
    return a*x+b;
}

double argumentForValue(double a, double b, int y){
    return (y-b)/a;
}


void globalFloodFill(layer& targetLayer, layer& pendingLayer, QColor repaintColor, int sx, int sy, int tolerance){
    QColor targetColor = getColor(targetLayer, sx, sy);
    for(int y=0; y<targetLayer.img.height();y++)for(int x=0; x<targetLayer.img.width();x++)
            if(getColor(targetLayer, x, y) == targetColor)setColor(repaintColor, pendingLayer, x, y);
}

void floodFill(layer& targetLayer, layer& alpha, QColor repaintColor, int sx, int sy, int tolerance){
    QColor targetColor = getColor(targetLayer, sx, sy);
    if(targetColor==repaintColor)return;
    std::stack<int> a;

    a.push(targetLayer.img.width()*sy+sx);

    int currentNode;
    int x;
    int y;
    int c=0;
    while(!a.empty()){
        c++;
        currentNode=a.top();
        x=currentNode%targetLayer.img.width();
        y=currentNode/targetLayer.img.width();
        a.pop();

        setColor(repaintColor,alpha,x,y);

        if(x-1>=0)if(getColor(alpha, x-1, y)==Qt::transparent)if(getColor(targetLayer,x-1,y)==targetColor) a.push(currentNode-1);
        if(x+1<targetLayer.img.width())if(getColor(alpha, x+1, y)==Qt::transparent)if(getColor(targetLayer,x+1,y)==targetColor) a.push(currentNode+1);
        if(y-1>=0)if(getColor(alpha, x, y-1)==Qt::transparent)if(getColor(targetLayer,x,y-1)==targetColor) a.push(currentNode-targetLayer.img.width());
        if(y+1<targetLayer.img.height())if(getColor(alpha, x, y+1)==Qt::transparent)if(getColor(targetLayer,x,y+1)==targetColor) a.push(currentNode+targetLayer.img.width());
    }
}


int cursorOffset(int offset, int coordinate){
    return offset+coordinate;
}


void applyLayer(layer& currentLayer, layer& pendingLayer){
    QPainter painter(&currentLayer.img);
    painter.setCompositionMode(QPainter::CompositionMode_SourceOver);
    painter.drawImage(0, 0, pendingLayer.img);
}

void eraseLayer(layer& targetLayer, layer& eraserMask){
    QPainter painter(&targetLayer.img);
    painter.setCompositionMode(QPainter::CompositionMode_DestinationOut);
    painter.drawImage(0, 0, eraserMask.img);
}

double getDistance(int Ax, int Ay, int Bx, int By){
    return pow((Ax-Bx)*(Ax-Bx)+(Ay-By)*(Ay-By),0.5);
}

double getDistanceSquared(int Ax, int Ay, int Bx, int By){
    return (Ax-Bx)*(Ax-Bx)+(Ay-By)*(Ay-By);
}

double squaredDistanceToSegment(double x, double y, const Point& start, const Point& end){
    const double deltaX = end.x - start.x;
    const double deltaY = end.y - start.y;
    const double segmentLengthSquared = deltaX * deltaX + deltaY * deltaY;
    if(segmentLengthSquared == 0) return (x - start.x) * (x - start.x) + (y - start.y) * (y - start.y);

    double projection = ((x - start.x) * deltaX + (y - start.y) * deltaY) / segmentLengthSquared;
    if(projection < 0) projection = 0;
    else if(projection > 1) projection = 1;

    const double closestX = start.x + projection * deltaX;
    const double closestY = start.y + projection * deltaY;
    return (x - closestX) * (x - closestX) + (y - closestY) * (y - closestY);
}

void drawCircle(layer& currentLayer, QColor color, int cx, int cy, double radius, int thickness){
    //if(!isInBounds(currentLayer, cx, cy))return;
    double PI = 3.14;
    if(radius==0)safeStamp(currentLayer, color, thickness, cx, cy);
    int d = radius/pow(2, 0.5);
    int pos;
    for(int i=0; i<=d; i++){
        pos=pow(radius*radius-i*i, 0.5);
        safeStamp(currentLayer, color, thickness, i+cx, pos+cy);
        safeStamp(currentLayer, color, thickness, -i+cx, pos+cy);
        safeStamp(currentLayer, color, thickness, i+cx, -pos+cy);
        safeStamp(currentLayer, color, thickness, -i+cx, -pos+cy);
        safeStamp(currentLayer, color, thickness, pos+cx, i+cy);
        safeStamp(currentLayer, color, thickness, -pos+cx, i+cy);
        safeStamp(currentLayer, color, thickness, pos+cx, -i+cy);
        safeStamp(currentLayer, color, thickness, -pos+cx, -i+cy);
    }
}

void drawElipse(layer& currentLayer, QColor color, double cx, double cy, double ex, double ey, int thickness){
    double radius = getDistance(cx, cy, ex, ey);
    double PI = 3.14;
    if(radius==0)safeStamp(currentLayer, color, thickness, cx, cy);
    double a = (cy==ey ? 1 : abs((cx-ex)/(cy-ey)));
    double b = (cx==ex ? 1 : abs((cy-ey)/(cx-ex)));
    double currentPos = pow(radius*radius, 0.5);
    double nextPos;
    //Main loop for drawing ellipse
    const int steps = static_cast<int>(radius) + (static_cast<int>(radius) < radius ? 1 : 0);
    for(int i=1; i<=steps; i++){
        const double xPos = i < radius ? i : radius;
        nextPos=pow(radius*radius-xPos*xPos, 0.5);
        safeDrawLineBetween(currentLayer, color, thickness, (i-1)*a+cx, currentPos*b+cy, xPos*a+cx, nextPos*b+cy);
        safeDrawLineBetween(currentLayer, color, thickness, -(i-1)*a+cx, currentPos*b+cy, -xPos*a+cx, nextPos*b+cy);
        safeDrawLineBetween(currentLayer, color, thickness, (i-1)*a+cx, -currentPos*b+cy, xPos*a+cx, -nextPos*b+cy);
        safeDrawLineBetween(currentLayer, color, thickness, -(i-1)*a+cx, -currentPos*b+cy, -xPos*a+cx, -nextPos*b+cy);
        currentPos = nextPos;
    }
    //Connecting gaps between upper and lower half of ellipse
    safeDrawLineBetween(currentLayer, color, thickness, radius*a+cx, 0*b+cy, radius*a+cx, 0*b+cy);
    safeDrawLineBetween(currentLayer, color, thickness, -radius*a+cx, 0*b+cy, -radius*a+cx, 0*b+cy);    
}

void LineTypeDebug(LINETYPE t){
    std::cout << "Line type:";
    if(t==LINETYPE::POINT) std::cout << "POINT" << std::endl;
    if(t==LINETYPE::VERTICAL) std::cout << "VERTICAL" << std::endl;
    if(t==LINETYPE::HORIZONTAL) std::cout << "HORIZONTAL" << std::endl;
    if(t==LINETYPE::FLAT) std::cout << "FLAT" << std::endl;
    if(t==LINETYPE::STEEP) std::cout << "STEEP" << std::endl;
}

void movePointTo(Point p, int destinationX, int destinationY){
    p.x = destinationX;
    p.y = destinationY;
}

Point nearestCanvasPixelToOutOfBoudnsLocation(Point outOfBoundsPoint, layer& sourcesLayer){
    int x = outOfBoundsPoint.x;
    int y = outOfBoundsPoint.y;
    if(x>sourcesLayer.img.width()-1){
        x = sourcesLayer.img.width()-1;
    } else if (x<0) {
        x = 0;
    }
    if(y>sourcesLayer.img.height()-1){
        y=sourcesLayer.img.height()-1;
    } else if (y<0){
        y = 0;
    }
    return Point(x, y);
}


void Scanline(std::vector<Line>& lines, layer& currentLayer, QColor color){

}


void BezjersLine(std::vector<Point>& points, layer& currentLayer, QColor color){
    std::vector<Point> segmentPoints;
    int i=0;
    for(;points.size()<i;i+=3){
        for(int j=0; j<4;j++)segmentPoints[j]=points[i+j];
        BezjersLineSegment(segmentPoints, currentLayer, color);
    }
    for(int j=0; j<points.size()-i;j++)segmentPoints[j]=points[i+j];
    //finishing touch, with mother's love
    BezjersLineSegment(segmentPoints, currentLayer, color);
}

void BezjersLineSegment(std::vector<Point>& Points, layer& currentLayer, QColor color){

}
