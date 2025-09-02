#include "keyborad.h"

int main(int argc, char *argv[]) 
{
    ros::init(argc, argv, "keyboard_node");
    KeyboardReader input;
    keyLoop(input);
    input.shutdown();
    return 0;
}

void keyLoop(KeyboardReader &input) 
{
    puts("正在读取键盘");
    puts("---------------------------");
    puts("按wsad进行乌龟移动");
    puts("按k进行瞬移");
    puts("按j进行发射子弹");
    ros::NodeHandle nh;
    ros::Publisher up = nh.advertise<std_msgs::Bool>("up", 10);
    ros::Publisher down = nh.advertise<std_msgs::Bool>("down", 10);
    ros::Publisher left = nh.advertise<std_msgs::Bool>("left", 10);
    ros::Publisher right = nh.advertise<std_msgs::Bool>("right", 10);
    ros::Publisher attack = nh.advertise<std_msgs::Bool>("attack", 10);
    ros::Publisher move = nh.advertise<std_msgs::Bool>("move", 10);
    
    bool mode = false;
    char c;
    while (ros::ok()) 
    {
        try 
        {
            input.readOne(&c);
        } catch (const std::runtime_error &) 
        {
            perror("read():");
            return;
        }
        if (c == KEYCODE_D || c == KEYCODE_d) 
        {
            // mode = !mode;
            mode = true;
            std_msgs::Bool msg;
            msg.data = mode;
            right.publish(msg);
        }
        if (c == KEYCODE_A || c == KEYCODE_a) 
        {
            // mode = !mode;
            mode = true;
            std_msgs::Bool msg;
            msg.data = mode;
            left.publish(msg);
        }
        if (c == KEYCODE_W || c == KEYCODE_w) 
        {
            // mode = !mode;
            mode = true;
            std_msgs::Bool msg;
            msg.data = mode;
            up.publish(msg);
        }
        if (c == KEYCODE_S || c == KEYCODE_s) 
        {
            // mode = !mode;
            std_msgs::Bool msg;
            msg.data = mode;
            down.publish(msg);
        }
        if (c == KEYCODE_K || c == KEYCODE_k) 
        {
            // mode = !mode;
            std_msgs::Bool msg;
            msg.data = mode;
            move.publish(msg);
        }
        if (c == KEYCODE_J || c == KEYCODE_j) 
        {
            // mode = !mode;
            std_msgs::Bool msg;
            msg.data = mode;
            attack.publish(msg);
        }
    }
}

KeyboardReader::KeyboardReader()
#ifndef _WIN32
        : kfd(0)
#endif
{
#ifndef _WIN32
    // get the console in raw mode
    tcgetattr(kfd, &cooked);
    struct termios raw{};
    memcpy(&raw, &cooked, sizeof(struct termios));
    raw.c_lflag &= ~(ICANON | ECHO);
    // Setting a new line, then end of file
    raw.c_cc[VEOL] = 1;
    raw.c_cc[VEOF] = 2;
    tcsetattr(kfd, TCSANOW, &raw);
#endif
}

void KeyboardReader::readOne(char *c) const 
{
#ifndef _WIN32
    long rc = read(kfd, c, 1);
    if (rc < 0) 
    {
        throw std::runtime_error("read failed");
    }
#else
    while (true) {
        HANDLE handle = GetStdHandle(STD_INPUT_HANDLE);
        INPUT_RECORD buffer;
        DWORD events;
        PeekConsoleInput(handle, &buffer, 1, &events);
        if (events > 0) {
            ReadConsoleInput(handle, &buffer, 1, &events);
            if (buffer.Event.KeyEvent.wVirtualKeyCode == VK_S) {
                *c = KEYCODE_S;
                return;
            }
        }
    }
#endif
}

void KeyboardReader::shutdown() 
{
#ifndef _WIN32
    tcsetattr(kfd, TCSANOW, &cooked);
#endif
}