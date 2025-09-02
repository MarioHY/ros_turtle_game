#include "config.h"
#include "../Util/Util.h"
#include "iostream"
Config::Config()
{
    //更新参数
    update();
}
Config& Config::getConfig()
{
    static Config config;
    return config;
}
void Config::update()
{
    ros::NodeHandle& nh = Util::getNodeHandle();
    nh.param("move_speed", move_speed, 2.0);
    nh.param("rotate_speed", rotate_speed, 2.0);
    nh.param("queueSize", queueSize, 10);
}