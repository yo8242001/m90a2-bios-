Setup\Security\"Smart USB Protection"


1> 设置成 "Disabled"
setup 选项不生效

2> 设置成 "Read Only"/"No Access"

OS 下behavior 由 Lenovo 提供的
USBFilterDriver_X32.sys
USBFilterDriver_X64.sys
control
=> OS下  资源管理器和设备管理器, USB device 状态请sync Lenovo

POST 过程中统一为"No Access", 即在F12/setup boot sequence 不可见

3> Smart USB Protection 如何区别普通机型和 Smart 机型
Lenovo ZhiQiang: 软件不是通过 SMI 去 check , 而是通过 WMI check 是否有 smart USB Protection 的功能

4> "Smart USB Protection" 不影响  USB camera, USB Loudspeaker