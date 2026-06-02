

1- SetupDataDefinition.sd  用于收集 L"Setup" items

2- TYPEDEFAndVARSTORE.sd  用于定义 Setup 下自定义的  Variable

3- Setup 界面 Security\Secure Boot *.sd & *.uni defined at 
    module LenovoPkg\Universal\SpecialItemsSupport\*

4- *.uni CRB 的 design 应该是: 后面的定义覆盖前面的. 覆盖的逻辑应该也同样适用后面定义中多出来的语种
