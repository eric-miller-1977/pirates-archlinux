mkdir ..\..\..\..\..\..\sdk\PS2\Lib\ReleaseNiProfileCW
copy /Y %1 ..\..\..\..\..\..\sdk\PS2\Lib\ReleaseNiProfileCW
attrib /S -R ..\..\..\..\..\..\sdk\PS2\Include\*
copy /Y ..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
@cls
@exit
