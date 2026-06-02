-------------------------------------------------------
-------------------------------------------------------
---------------Popup Menu Capsule Update --------------
-------------------------------------------------------
-------------------------------------------------------

1.Set TOKEN "POPUP_MENU_CAPSULE_UPDATE" -> 1
**需要保证 Token = "FWCAPSULE_FILE_FORMAT" "=" "1"

2.ADD ELINK ,添加 Capsule 文件在文件系统中的(FileSystem)路径
请参考
ELINK
    Name  = 'L"\\IMAGEFW.rom",'
    Parent  = "PopupMenuCapsuleUpdateDir"
    InvokeOrder = AfterParent
End

或

ELINK
    Name  = 'L"\\EFI\\BOOT\\IMAGEFW.rom",'
    Parent  = "PopupMenuCapsuleUpdateDir"
    InvokeOrder = AfterParent
End

3.F12 Popup menu 中对应的sub 界面命名见OemExBootOrderStr.uni
"Upgrade System Firmware"