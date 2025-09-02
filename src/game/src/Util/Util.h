#ifndef _UTIL_H_
#define _UTIL_H_
#include "ros/ros.h"
#include "geometry_msgs/Twist.h"
#include "turtlesim/Kill.h"
#include "turtlesim/Spawn.h"
#include "turtlesim/Pose.h"
#include "iostream"
namespace Util
{
    //判断某信息是否存在
    bool turtleExists(const std::string serch_topic);

    ros::NodeHandle& getNodeHandle();
    //获取kill服务的客户端实例
    ros::ServiceClient &getClientKill();

    //获取spawn服务的客户端实例
    ros::ServiceClient &getClientSpawn();

    //删除乌龟，默认名字是turtle1，也就是最初的乌龟
    bool killTurtle(const std::string &name = "turtle1");

    //生成乌龟，默认坐标为(5.5, 5.5)，角度为0
    bool addTurtle(const std::string &name, float x = 5.5, float y = 5.5, float theta = 0);

    //为乌龟更新速度生成Publisher
    ros::Publisher getVelPublisher(const std::string &name, int queueSize);

    /**
     * 接受其他参数
     * @param name 乌龟的名字
     * @param queueSize 队列的长度
     * @param fp 回调函数
     */
    template<class T>
    ros::Subscriber getSubscriber(const std::string &topic, int queueSize,
                                  const boost::function<void(const T &)> &fp) 
                                  {
        return getNodeHandle().subscribe<T>(topic, queueSize, fp);
    }
    /**
     * 接受其他参数
     * @param name 乌龟的名字
     * @param queueSize 队列的长度
     * @param t 用于接收的变量
     */
    template<class T>
    ros::Subscriber getSubscriber(const std::string &topic, int queueSize, T &t) 
    {
        return getSubscriber<T>(topic, queueSize, [&t](const T &msg) 
        {
            t = msg;
        });
    }
    //为乌龟生成获取位置的Subscriber
    ros::Subscriber getPoseSubscriber(const std::string &name, int queueSize,
                                      const boost::function<void(const turtlesim::Pose &)> &fp);
                                      
    ros::Subscriber getPoseSubscriber(const std::string &name, int queueSize, turtlesim::Pose &pose);
    //使乌龟转圈，速度默认为1
    void rotate(const ros::Publisher &publisher, double speed = 1);
    //让乌龟走路
    void move(const ros::Publisher &publisher, double linearX, double angularZ);
    //让乌龟向目标地点移动
    void move(const turtlesim::Pose &start, const turtlesim::Pose &end, const ros::Publisher &publisher,
              double rotateSpeed, double moveSpeed, double frequency, bool flag);

}
#endif