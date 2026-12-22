mkdir ..\..\..\..\..\..\sdk\PS2\Lib\DebugMemoryCW
copy /Y %1 ..\..\..\..\..\..\sdk\PS2\Lib\DebugMemoryCW
attrib /S -R ..\..\..\..\..\..\sdk\PS2\Include\*
copy /Y ..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.h ..\..\..\..\..\..\sdk\PS2\Include
copy /Y ..\..\..\Ni*.inl ..\..\..\..\..\..\sdk\PS2\Include
@cls
@exit
