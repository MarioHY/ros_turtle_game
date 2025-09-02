#include <random>
#include "iostream"
#include "../Util/Util.h"
bool key[6] = {false};
int count = 100;
int value = 0;
float random_num_x;
float random_num_y;
// std::uniform_real_distribution<double> distribution(0, 11);//均匀分布
// std::random_device rd;//随机数种子
// std::mt19937 gen(rd());//随机数引擎
// int random_num = distribution(gen);
void enemy_spawn()
{
    for(int i = 1;i <= 5;i++)
    {
        if(!key[i])
        {
            random_num_x = rand() % 11 + 0.5;
            random_num_y = rand() % 11 + 0.5;
            Util::addTurtle("turtle" + std::to_string(i+1), random_num_x, random_num_y, 1.57);
            key[i] = true;
            break;
        }
    }
}
int main(int argc, char *argv[])
{
    setlocale(LC_ALL,"");
    ros::init(argc,argv,"enemy_spawn");
    ros::NodeHandle nh;
    ros::Rate rate(10);
    ros::Subscriber p[6];
    turtlesim::Pose pose[6];
    pose[0].x = 0;
    pose[0].y = 0;
    ros::Publisher pub[6];
    turtlesim::Pose attack_pose;
    attack_pose.x = 0;
    attack_pose.y = 0;
    ros::Subscriber attack_sub = Util::getPoseSubscriber("attack", 10, attack_pose);
    bool ison = false;
    p[0] = Util::getPoseSubscriber("turtle1", 10, pose[0]);
    for(int i = 1;i<=5;i++)
    {
        p[i] = Util::getPoseSubscriber("turtle" + std::to_string(i+1), 10, pose[i]);
    }
    for(int i = 1; i <= 5;i++)
    {
        pub[i] = Util::getVelPublisher("turtle" + std::to_string(i+1), 10);
    }
    // ROS_INFO("%f %f", random_num_x,random_num_y);
    while (ros::ok())
    {
        if(count == 100)
        {
            count = 0;
            enemy_spawn();
        }
        count++;
        //敌人到角色
        // for(int i = 1;i<=5;i++)
        // {
        //     if(key[i])
        //     {
        //         if(attack_pose.x != 0 && attack_pose.y !=0)
        //         {
        //             if(sqrt(pow(pose[0].x - pose[i].x, 2) + pow(pose[0].y - pose[i].y, 2)) < 0.5)
        //             {   
        //                 puts("game over!");
        //                 std::cout<<"分数为:"<<value<<std::endl;
        //                 Util::killTurtle("turtle1");
        //                 // return 0;
        //                 key[i] = false;
        //             }
        //         }
        //     }
        // }
        //子弹到敌人
        for(int i = 1;i<=5;i++)
        {
            if(key[i])
            {
                Util::move(pose[i], pose[0],pub[i],1, 1, 10, 1);
                if(attack_pose.x != 0 && attack_pose.y !=0)
                {
                    if(sqrt(pow(attack_pose.x - pose[i].x, 2) + pow(attack_pose.y - pose[i].y, 2)) < 0.5)
                    {   
                        Util::killTurtle("turtle" + std::to_string(i+1));
                        value++;
                        key[i] = false;
                    }
                }
            }
        }

        rate.sleep();
        ros::spinOnce();
    }
    
    return 0;
}
