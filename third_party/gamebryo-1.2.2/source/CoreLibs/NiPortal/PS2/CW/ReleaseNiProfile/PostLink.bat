MKDIR ..\..\..\..\..\sdk\PS2\Lib\ReleaseNiProfileCW
COPY /Y %1 ..\..\..\..\..\sdk\PS2\Lib\ReleaseNiProfileCW
ATTRIB /S -R ..\..\..\..\..\sdk\PS2\Include\*
IF EXIST ..\..\Ni*.h COPY /Y ..\..\Ni*.h ..\..\..\..\..\sdk\PS2\Include
IF EXIST ..\..\Ni*.inl COPY /Y ..\..\Ni*.inl ..\..\..\..\..\sdk\PS2\Include
IF EXIST ..\..\..\Ni*.h COPY /Y ..\..\..\Ni*.h ..\..\..\..\..\sdk\PS2\Include
IF EXIST ..\..\..\Ni*.inl COPY /Y ..\..\..\Ni*.inl ..\..\..\..\..\sdk\PS2\Include
REM @CLS
REM @EXIT
