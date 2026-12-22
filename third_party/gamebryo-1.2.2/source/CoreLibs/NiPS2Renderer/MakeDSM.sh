# MakeDSM.sh

SCE_BIN_PATH="/usr/local/sce/ee/gcc/bin"
CC="ee-gcc"
BASEDIR=`pwd` 
ORIGEXT="dvpasm"
OUTEXT="dsm"

#shopt -s nocaseglob

echo "Working Directory is $BASEDIR"

for i in *.$ORIGEXT
do
    FILE=`echo $i | cut -f1 -d.`
    echo " Preprocessing $i to $FILE.dsm"
    $SCE_BIN_PATH/$CC -P -x assembler-with-cpp -E $i -o $FILE.$OUTEXT
done
