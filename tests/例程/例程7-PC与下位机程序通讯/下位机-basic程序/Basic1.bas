 '轴参数初始化
 base(0,1,2)
 atype = 1,1,1
 units = 10,10,10
 speed = 100,100,100
 accel = 1000,1000,1000
 decel = 1000,1000,1000
 
 global data1 			'全局变量 上位机可访问
 data1 = 0
 
 dim curcmd 
 curcmd = 0
 
 '主程序，通过上位机传递的MODBUS值触发运动
 while 1
	if modbus_long(0) <> 0 then
		curcmd = modbus_long(0)
		modbus_long(0) = 0
	
		if curcmd = 1 then			'执行动作1
			base(0,1,2)
			moveabs(MODBUS_IEEE(10),MODBUS_IEEE(12),MODBUS_IEEE(14))
			data1 = 1
		elseif curcmd = 2 then			'执行动作2
			base(0,1,2)
			moveabs(MODBUS_IEEE(20),MODBUS_IEEE(22),MODBUS_IEEE(24))
			data1 = 2
		elseif curcmd = 3 then			'执行动作3
			base(0,1,2)
			cancel(2)
			data1 = 3
		elseif curcmd = 4 then			'执行动作4
			base(0,1,2)
			cancel(2)
			wait IDLE
			
			dpos(0) = 0
			dpos(1) = 0
			dpos(2) = 0
			data1 = 4
		endif
	endif 
	
 wend