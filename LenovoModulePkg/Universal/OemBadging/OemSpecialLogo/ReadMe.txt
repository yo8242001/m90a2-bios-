 
添加另外一个special logo：
    1. 当前module 默认最大support 的 特殊logo 为一个，即lenovo 能源之星logo，
另外module已配置好除能源之星logo 外的另外一个logo：GifLogo.gif，ODM 如
需显示两个special logo 可以直接将token ：MAX_SPECIAL_LOGO_SUPPORTED
改为2，并替换GifLogo.gif，相印的图片信息需要填到table：SpecialLogoData中去。
    2. TSE 默认只support BMP logo，需打开相印token：SETUP_GIF_LOGO_SUPPORT.
SETUP_JPEG_LOGO_SUPPORT. 等。
    3. 若要support 两个以上的special logo,可以参考GifLogo 添加。
动态判断是否要画special logo：
    3.1 需要根据logo index 将相印的code 加到CheckLogoAllowed 这个function 里。
可以参考能源之星logo的判断。
    4. 各logo之间不能相互覆盖影响。
     

