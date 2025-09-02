#ifndef _CONFIG_H
#define _CONFIG_H

#include "iostream"
#include "ros/ros.h"
class Config
{
public:
    double move_speed;//移动速度
    double rotate_speed;//旋转速度
    int queueSize;//队列长度
private:
    Config();
public:
    void update();
    static Config& getConfig();
};  

#endif