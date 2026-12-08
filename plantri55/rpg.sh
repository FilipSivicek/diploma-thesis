#!/bin/bash
#reducable poles (pairs) generator - rpg
echo "Starting poles generator"

poles="5"
sizes="5 6 7 8 9 10 11 12 13 14 15 16 17"

if [ ! -d "./bin" ]; then
    mkdir ./bin
fi

for ps in $poles; do
    make possible_${ps}_poles
    make ${ps}_poles_reducer

    if [ ! -d "./reducable_${ps}_poles" ]; then
        mkdir ./reducable_${ps}_poles
    fi

    if [ ! -d "./reduced_${ps}_poles" ]; then
        mkdir ./reduced_${ps}_poles
    fi

    for size in $sizes; do
        ./bin/possible_${ps}_poles -dac4 $size ./reducable_${ps}_poles/${size}.txt
        time ./bin/${ps}_poles_reducer ./reducable_${ps}_poles/${size}.txt > ./reduced_${ps}_poles/${size}.txt
    done
done
    
