#!/bin/sh
ls *.SAC> list

for next in `cat list`
do


./cut_sac $next  0 512


done
