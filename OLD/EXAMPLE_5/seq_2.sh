#!/bin/bash

source ./tdmt.config.linux
#REDI_MT_BINDIR=/home/edahi/Desktop/MTPACKAGE_new/MTCODE/BIN

NN_cut=200
NN_GF=1024
NN_sample=120

DT_GF=0.5
DT_int=1.0


#empieza a preparar los sismogramas

ls *.SAC> list

for next in `cat list`
do

./cut_sac $next  0 $(($NN_cut+1))

done


ls *E.SAC_cut> listE
ls *N.SAC_cut> listN
ls *Z.SAC_cut> listZ


ls *E.M.SAC> listE
ls *N.M.SAC> listN
ls *Z.M.SAC> listZ


EVLO=$1
EVLA=$2
LCRN=$3
HCRN=$4


#-121.464 36.755  0.02 0.05

echo $EVLO
echo $EVLA
echo $LCRN
echo $HCRN


contE=0;
for next in `cat listE`
do
contE=$((contE+1))
done

contN=0;
for next in `cat listN`
do
contN=$((contN+1))
done


contZ=0;
for next in `cat listZ`
do
contZ=$((contZ+1))
done


if (($contN != $contE &&  $contN != $contZ && $contE != $contZ)); then
echo  not all N E Z components present.
exit
fi


read -a nameE <<< `cat listE`
read -a nameN <<< `cat listN`
read -a nameZ <<< `cat listZ`


#echo ${nameE[@]}



for ((k=0;k<contE;k++))
do


IFS='.'  read -ra splited_E <<< ${nameE[k]}
IFS='.'  read -ra splited_N <<< ${nameN[k]}
IFS='.'  read -ra splited_Z <<< ${nameZ[k]}

sac << eof

setbb dt_int "${DT_int}"
getbb dt_int

setbb nameE "${nameE[k]}"
getbb nameE

setbb nameN "${nameN[k]}"
getbb nameN

setbb nameZ "${nameZ[k]}"
getbb nameZ

setbb lcrn $LCRN
getbb lcrn

setbb hcrn $HCRN
getbb hcrn

setbb evla $EVLA
getbb evla

setbb evlo $EVLO
getbb evlo

setbb zp_file_E "${splited_E[7]}_${splited_E[9]}.zp"
getbb zp_file_E

setbb zp_file_N "${splited_N[7]}_${splited_N[9]}.zp"
getbb zp_file_N

setbb zp_file_Z "${splited_Z[7]}_${splited_Z[9]}.zp"
getbb zp_file_Z


read %nameE
rmean
transfer from polezero s  zp/%zp_file_E
mul 100
ch evla %evla evlo %evlo
write tmpe

read %nameN
rmean
transfer from polezero s  zp/%zp_file_N
mul 100
ch evla %evla evlo %evlo
write tmpn


read %nameZ
rmean
transfer from polezero s  zp/%zp_file_Z
mul 100
ch evla %evla evlo %evlo
write tmpz


read tmpe tmpn
rot
read more tmpz
int
bp co %lcrn %hcrn p 2
interpolate delta %dt_int
write tmp2 tmp1 tmp3

r tmpe
lh
 
quit
quit
eof

$REDI_MT_BINDIR/sac2helm out=${splited_E[7]}.helm

done

exit



#empieza a calcular las funciones de Green
z=8
gf_in="MODEL.gil$z"

R=20
startdist=${R}
distitr=30
ddist=5

gf_name=bacal

echo ./model_exe $gf_in $NN_GF $DT_GF $z $startdist $distitr $ddist
     ./model_exe $gf_in $NN_GF $DT_GF $z $startdist $distitr $ddist



#rm GREEN.1
#$REDI_MT_BINDIR/FKRPROG <${gf_in}


echo ./run_fkrsort ${gf_name} $startdist $z $distitr $ddist  $NN_GF $DT_GF

     ./run_fkrsort ${gf_name} $startdist $z $distitr $ddist  $NN_GF $DT_GF


ls *.disp> list

for next in `cat list`
do

  IFS='.'  read -ra next_splited <<< $next

  csh ./run_filter $next ${next_splited[0]} $LCRN $HCRN $NN_GF $DT_GF $NN_cut $DT_int

done





#imprime la primera parte del archivo mt_inv.in

declare -a R_array

rm mt_inv.in
echo ${contE} $z 1 1 >> mt_inv.in

read -a nameE <<< `cat listE`

cont=0
for next in `cat listE`
do

IFS=' '  read -ra delta_azimuth <<< `./dist_sac ${next}  ${EVLO} ${EVLA}`
IFS=' '  read  dist <<< `./distance_sac ${next}  ${EVLO} ${EVLA}`

R_array[${cont}]=${dist}

echo  ${splited_E[7]}_${splited_E[8]}.helm ${delta_azimuth[@]} ${zcor} $NN_cut >> mt_inv.in
echo  ${splited_E[7]}_${splited_E[8]}.helm ${delta_azimuth[@]} ${zcor} $NN_cut 

cont=$((${cont}+1))

done






numR=${cont}

var=${startdist}

dist_array[0]=${var}


for (( k=1;k<=${distitr};k++))
do

var=$((${var}+${ddist}))

dist_array[k]=${var}

done

echo ${dist_array[@]}








cont_gf=0

for ((k=0;k<numR;k++))
do

   for ((l=0;l<distitr;l++))
   do

      a=${dist_array[${l}]}
      b=${dist_array[${l}+1]}
      c=${R_array[${k}]}
#      echo k ${k} l ${l}  greater_than ${a} ${b} ${c}
#      ./greater_than ${a} ${b} ${c}
      read  op <<< `./greater_than ${a} ${b} ${c}`
      if (( $op==1 )) ; then
#         echo k ${k} l ${l} ${a} ${b} ${c}
         ./inter_gf ${gf_name} $z $a $b $c ${gf_name}_$cont_gf
         cont_gf=$((${cont_gf}+1))
      fi
    

   done



done







for (( k=0;k<${numR};k++))
do

echo ${gf_name}_$k 0 $NN_cut >> mt_inv.in

done


$REDI_MT_BINDIR/tdmt_invc>plot
$REDI_MT_BINDIR/psigl<plot>plot.ps


