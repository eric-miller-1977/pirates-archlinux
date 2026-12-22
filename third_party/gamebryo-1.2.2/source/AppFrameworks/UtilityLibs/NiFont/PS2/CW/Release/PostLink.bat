mkdir ..\..\..\..\..\..\sdk\PS2\Lib\ReleaseCW
copy /Y %1 ..\..\..\..\..\..\sdk\PS2\Lib\ReleaseCW
attrib /S -R ..\..\..\..\..\..\sdk\PS2\Include\*
copy /Y ..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
@cls
@exit
