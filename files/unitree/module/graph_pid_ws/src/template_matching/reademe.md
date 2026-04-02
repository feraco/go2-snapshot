  使用手册：

  首先，本功能包包含两个程序，分别是：

    1. 创建pcd的程序 ：save_pcd.launch.py  
    2. 模板匹配程序 :template_matching.launch.py
  

  1. 如何创建pcd？（ 需要在终端source环境变量 ）
      - 使用 默认名字 启动指令为：
        ```
        ros2 launch template_matching save_pcd.launch.py 
        ```
      - 支持 自定义名字 指令为（ 举例名字pcd文件的名字为new ）:
        ```
        ros2 launch template_matching save_pcd.launch.py map_name:=new             
        ```
      - 启动完毕后按照要求做完规定动作，然后发布话题保存地图：
        ```
        ros2 topic pub /save_flag std_msgs/msg/Bool "data: true" -1
        ```
        然后就可以关闭ros程序了。

      地图会保存在 {workspaces}/src/task/maps/recharge_pcd 目录下。

  2. 如何进行模板匹配？   ( 需要在终端source环境变量 ) 

      - 使用 默认名字 启动指令为：
        ```
        ros2 launch template_matching template_matching.launch.py
        ```
      - 支持自定义名字，指令为（ 举例名字pcd文件的名字为new ）:
        ```
        ros2 launch template_matching template_matching.launch.py map_name:=new  
        ```
      - 程序启动后，发送启动指令 ：
        ```sh
        ros2 topic pub /recharge_pub graph_msg/msg/Node "node_name: []
        node_position_x: []
        node_position_y: []
        node_yaw: []
        node_attribute: []
        undefined: []
        node_state_2: []
        node_state_3: []" -1
        ```
      然后，程序就会开始进行模板匹配，当程序到达目标点后，会自动停止运动,同时终端会显示成功到达，此时可以关闭程序 。

