#ifndef _KEYBOARDNODE_H
#define _KEYBOARDNODE_H

#include <ros/ros.h>
#include <std_msgs/Bool.h>
#ifndef _WIN32
# include <termios.h>
# include <unistd.h>
#else
# include <windows.h>
#endif
//a左
#define KEYCODE_A 65
#define KEYCODE_a 97
//w上
#define KEYCODE_W 87
#define KEYCODE_w 119
//s下
#define KEYCODE_S 83
#define KEYCODE_s 115
//d右
#define KEYCODE_D 68
#define KEYCODE_d 100
//k瞬移
#define KEYCODE_K 75
#define KEYCODE_k 107
//j攻击
#define KEYCODE_J 74
#define KEYCODE_j 106

class KeyboardReader 
{
#ifndef _WIN32
private:
    int kfd;
    struct termios cooked{};
#endif
public:
    KeyboardReader();

    void readOne(char *c) const;

    void shutdown();
};

void keyLoop(KeyboardReader& input);

#endif 
