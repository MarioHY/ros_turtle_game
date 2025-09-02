#include "ros/ros.h"
#include "Util.h"
namespace Util
{
    bool turtleExists(const std::string serch_topic)
    {
        std::string topic = serch_topic;
        ros::master::V_TopicInfo topics;
        if(ros::master::getTopics(topics))
        {
            for(const auto& topic_info : topics)
            {
                if(topic_info.name == topic)
                {
                    return true;
                }
            }
        }
        return false;
    }
    ros::NodeHandle& getNodeHandle()
    {
        static ros::NodeHandle nh;
        return nh;
    }

    ros::ServiceClient &getClientKill() 
    {
        static ros::ServiceClient clientKill = getNodeHandle().serviceClient<turtlesim::Kill>("/kill");
        clientKill.waitForExistence();
        return clientKill;
    }

    ros::ServiceClient &getClientSpawn() 
    {
        static ros::ServiceClient clientSpawn = getNodeHandle().serviceClient<turtlesim::Spawn>("/spawn");
        clientSpawn.waitForExistence();
        return clientSpawn;
    }

    bool killTurtle(const std::string &name) 
    {
        turtlesim::Kill msg;
        msg.request.name = name;
        bool isSuccess = getClientKill().call(msg);
        if (!isSuccess)
        {
            ROS_WARN("杀死乌龟失败: %s", name.c_str());
        }
        return isSuccess;
    }
    /**
     * 添加乌龟
     * @param name 乌龟的名字
     * @param x x坐标 (0-10)
     * @param y y坐标 (0-10)
     * @param theta 初始角度，弧度制，逆时针旋转，theta为0的时候指向x轴正方向（右方）
     * @return
     */
    bool addTurtle(const std::string &name, float x, float y, float theta) 
    {
        turtlesim::Spawn msg;
        msg.request.name = name;
        msg.request.x = x;
        msg.request.y = y;
        msg.request.theta = theta;
        bool isSuccess = getClientSpawn().call(msg);
        if (!isSuccess) 
        {
            ROS_WARN("生成乌龟失败: %s", name.c_str());
        }
        return isSuccess;
    }

    /**
     * 获取发布乌龟移动和旋转速度的发布者
     * @param name 乌龟的名字
     * @param queueSize 队列的长度
     */
    ros::Publisher getVelPublisher(const std::string &name, int queueSize) 
    {
        return getNodeHandle().advertise<geometry_msgs::Twist>("/" + name + "/cmd_vel", queueSize);
    }

    /**
     * 接收乌龟的参数
     * @param name 乌龟的名字
     * @param queueSize 队列的长度
     * @param fp 回调函数
     */
    ros::Subscriber getPoseSubscriber(const std::string &name, int queueSize,
                                      const boost::function<void(const turtlesim::Pose &)> &fp)
                                       {
        return getSubscriber("/" + name + "/pose", queueSize, fp);
    }

    /**
     * 接收乌龟的参数
     * @param name 乌龟的名字
     * @param queueSize 队列的长度
     * @param pose 用于接收的变量
     */
    ros::Subscriber getPoseSubscriber(const std::string &name, int queueSize, turtlesim::Pose &pose) 
    {
        return getSubscriber("/" + name + "/pose", queueSize, pose);
    }

    /**
     * 原地旋转
     * @param angularZ 旋转速度，弧度制，逆时针旋转
     */
    void rotate(const ros::Publisher &publisher, double angularZ) 
    {
        geometry_msgs::Twist msg;
        msg.angular.z = angularZ;
        publisher.publish(msg);
    }

    /**
     * 移动
     * @param linearX 前进速度
     * @param angularZ 旋转速度，弧度制，逆时针旋转
     */
    void move(const ros::Publisher &publisher, double linearX, double angularZ) 
    {
        geometry_msgs::Twist msg;
        msg.linear.x = linearX;
        msg.angular.z = angularZ;
        publisher.publish(msg);
    }

    /**
    * 让乌龟向目标地点移动
    * @param start 乌龟的当前坐标
    * @param end 目标
    * @param publisher 移动消息的发布者
    * @param rotateSpeed 乌龟旋转速度
    * @param moveSpeed 乌龟移动速度
    * @param flag 乌龟的移动模式
    *             true - 一边调整方向一边移动
    *             false - 先把调整方向再移动
    */
    void move(const turtlesim::Pose &start, const turtlesim::Pose &end, const ros::Publisher &publisher,
              double rotateSpeed, double moveSpeed, double frequency, bool flag) 
              {
        //计算斜边长度，也就是距离
        double distance = hypot(start.x - end.x, start.y - end.y);
        if (distance < 0.1) 
        {
            //到达目标
            double theta = end.theta - start.theta;
            //只有差值大于发布速度所对应的单位旋转范围
            if (theta > rotateSpeed / frequency) 
            {
                move(publisher, 0, -rotateSpeed);
            } 
            else if (theta < -rotateSpeed / frequency) 
            {
                move(publisher, 0, rotateSpeed);
            } 
            else if (abs(theta) > 0.01) 
            {
                move(publisher, 0, theta * frequency);
            } 
            else 
            {
                move(publisher, 0, 0);
            }
            return;
        }
        //目标地点的角度
        double targetTheta = atan2(end.y - start.y, end.x - start.x);
        //算出当前角度与目标地点的夹角
        double theta = targetTheta - start.theta;
        // 进行角度矫正
        if (theta > M_PI) 
        {
            theta -= 2 * M_PI;
        } 
        else if (theta < -M_PI) 
        {
            theta += 2 * M_PI;
        }
        // 如果大于的单位移动距离的话，就要速度标量，接近接立即减速
        double moveSpeed0 = (distance > moveSpeed / frequency) ? moveSpeed : (distance * frequency);
        // 当flag等于1时，进行边旋转，边移动
        if (theta > rotateSpeed / frequency) 
        {
            //目标在左边
            move(publisher, flag ? moveSpeed0 : 0, rotateSpeed);
        } 
        else if (theta < -rotateSpeed / frequency) 
        {
            //目标在右边
            move(publisher, flag ? moveSpeed0 : 0, -rotateSpeed);
        } 
        else if (abs(theta) > 0.01) 
        {
            //目标在偏前方
            move(publisher, flag ? moveSpeed0 : 0, theta * frequency);
        } 
        else 
        {
            //目标在正前方
            move(publisher, moveSpeed0, 0);
        }
    }

}

    