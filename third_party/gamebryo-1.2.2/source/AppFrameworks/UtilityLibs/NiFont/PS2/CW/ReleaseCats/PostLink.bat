mkdir ..\..\..\..\..\..\sdk\PS2\Lib\ReleaseCatsCW
copy /Y %1 ..\..\..\..\..\..\sdk\PS2\Lib\ReleaseCatsCW
attrib /S -R ..\..\..\..\..\..\sdk\PS2\Include\*
copy /Y ..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
@cls
@exit
