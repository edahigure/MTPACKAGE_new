#!/bin/bash


EVLO=$1
EVLA=$2



EVLO=-123.6
EVLA=48.3 

z=8

NN=120


zcor=0


#IFS=' '  read -ra lon_lat <<< `./dist_sac 2011.233.04.00.00.0000.TA.D03D.BHE.SAC_cut  ${EVLO} ${EVLA}`

#echo  ${lon_lat[@]}


ls *E.SAC_cut> listE

N_stations=0;

for next in `cat listE`
do
N_stations=$((${N_stations}+1))
done



echo ${N_stations} $z 1 1


read -a nameE <<< `cat listE`

cont=0
for next in `cat listE`
do

IFS='.'  read -ra splited_E <<< ${nameE[cont]}
IFS=' '  read -ra lon_lat <<< `./dist_sac ${next}  ${EVLO} ${EVLA}`

echo  ${splited_E[7]}_${splited_E[8]}.helm ${lon_lat[@]} ${zcor} $NN

cont=$((${cont}+1))

done












