make all
port=1102 #my birthday
clients=8
echo -e "starting gateway "
./sensor_gateway $port $clients &
sleep 3
echo -e 'starting 3 sensor nodes'
./sensor_node 15 1 127.0.0.1 $port &
sleep 2
./sensor_node 21 3 127.0.0.1 $port &
sleep 2
./sensor_node 37 2 127.0.0.1 $port &
sleep 5
./sensor_node 49 0 127.0.0.1 $port &
./sensor_node 112 0 127.0.0.1 $port &
sleep 5
./sensor_node 129 2 127.0.0.1 $port &
sleep 2
./sensor_node 132 2 127.0.0.1 $port &
sleep 2
./sensor_node 142 2 127.0.0.1 $port &
sleep 11
killall sensor_node
sleep 30
killall sensor_gateway
