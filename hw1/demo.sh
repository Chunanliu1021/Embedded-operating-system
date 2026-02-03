set -x #prints each command and its arguments to the terminal before executing it
# set -e #Exit immediately if a command exits with a non-zero status

rmmod -f hw1_driver.ko 

insmod hw1_driver.ko 

./hw1
