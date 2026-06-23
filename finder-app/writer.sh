#!/bin/bash
if [ -z "$1" ] || [ -z "$2" ]; then
    echo "Error: two arguments required"
    exit 1
fi
writefile=$1
writestr=$2
mkdir -p "$(dirname "$writefile")"
echo "$writestr" > "$writefile"
if [ $? -ne 0 ]; then
    echo "Error: could not create file"
    exit 1
fi
