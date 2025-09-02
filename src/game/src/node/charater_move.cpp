#include "ros/ros.h"
#include "actionlib/client/simple_action_client.h"
#include "../Util/Util.h"
#include "std_msgs/String.h"
#include "std_msgs/Bool.h"
#include "../config/config.h"
#include "geometry_msgs/Twist.h"
#include "iostream"
bool ison = false;
int main(int argc, char *argv[])
{
    setlocale(LC_ALL,"");
    ros::init(argc,argv,"charater_move_pub");
    ros::NodeHandle nh;
    ros::Rate rate(10);
    turtlesim::Pose pose;//位姿
    turtlesim::Pose ballet_pose;
    ballet_pose.x = 0;
    ballet_pose.y = 0;
    turtlesim::Pose aim_pose;//瞬移后的位姿
    std_msgs::Bool up;
    std_msgs::Bool down;
    std_msgs::Bool left;
    std_msgs::Bool right;
    std_msgs::Bool attack;
    std_msgs::Bool move;
    // 获得角色的对象
    auto _up = Util::getSubscriber("up", Config::getConfig().queueSize, up);
    auto _down = Util::getSubscriber("down", Config::getConfig().queueSize, down);
    auto _left = Util::getSubscriber("left", Config::getConfig().queueSize, left);
    auto _right = Util::getSubscriber("right", Config::getConfig().queueSize, right);
    auto _attack = Util::getSubscriber("attack", Config::getConfig().queueSize, attack);
    auto _move = Util::getSubscriber("move", Config::getConfig().queueSize, move);
    auto charater_pub = Util::getVelPublisher("turtle1", Config::getConfig().queueSize);
    auto ballet_pub = Util::getVelPublisher("attack", Config::getConfig().queueSize);
    ros::Subscriber pose_sub = Util::getPoseSubscriber("turtle1", Config::getConfig().queueSize, pose);
    ros::Subscriber ballet_sub = Util::getPoseSubscriber("attack", Config::getConfig().queueSize, ballet_pose);
    Config& config = Config::getConfig();
    while (ros::ok())
    {
        // std::getline(std::cin, goal.shape);
        // std::cin >> shaped;
        // if(up.data && left.data)
        // {
        //     Util::move(charater_pub, config.move_speed, config.rotate_speed);
        //     up.data = false;
        //     left.data = false;
        // }
        // if(up.data && right.data)
        // {
        //     Util::move(charater_pub, config.move_speed, -config.rotate_speed);
        //     up.data = false;
        //     right.data = false;
        // }
        if(ison)//判断乌龟子弹是否存在
        {
            Util::move(ballet_pub, 2, 0);
        }
        if(up.data)
        {
            Util::move(charater_pub, config.move_speed, 0);
            up.data = false;
        }
        if(down.data)
        {
            Util::move(charater_pub, -config.move_speed, 0);
            down.data = false;
        }
        if(left.data)
        {
            Util::move(charater_pub, 0, config.rotate_speed);
            left.data = false;
        }
        if(right.data)
        {
            Util::move(charater_pub, 0, -config.rotate_speed);
            right.data = false;
        }
        if(attack.data && !ison)
        {
            Util::addTurtle("attack", pose.x, pose.y,pose.theta);
            attack.data = false;
            ison = true;//存在乌龟子弹
        }
        if(move.data)
        {
            aim_pose.x = pose.x + 2 * cos(pose.theta);
            aim_pose.y = pose.y + 2 * sin(pose.theta);
            aim_pose.theta = pose.theta;
            Util::killTurtle("turtle1");
            Util::addTurtle("turtle1", aim_pose.x, aim_pose.y, aim_pose.theta);
            move.data = false;
        }
        if(ballet_pose.x != 0 && ballet_pose.y !=0)
        {
            if((ballet_pose.x < 0.5 || ballet_pose.x > 10.5 || ballet_pose.y < 0.5 || ballet_pose.y > 10.5) && ison )
            {
                Util::killTurtle("attack");
                ison = false;
                ballet_pose.x = 0;
                ballet_pose.y = 0;
            }
        }

        rate.sleep();
        ros::spinOnce();
    }
    return 0;
}
