#include "RaftNode.hpp"
#include "NetworkSimulator.hpp"

#include <iostream>
#include <thread>


int main()
{

    auto network =
    std::make_shared<NetworkSimulator>();


    for(int i=0;i<3;i++)
    {

        network->registerNode(

            std::make_shared<RaftNode>(
                i,
                network
            )

        );

    }



    std::cout
    <<
    "Starting Raft cluster...\n";



    for(auto node:network->nodes)
    {
        node->start();
    }



    std::this_thread::sleep_for(
        std::chrono::seconds(5)
    );



    std::cout
    <<
    "\nSimulation Completed\n";


    for(auto node:network->nodes)
    {
        node->alive=false;
    }


    return 0;

}