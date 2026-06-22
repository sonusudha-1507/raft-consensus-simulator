#include "RaftNode.hpp"
#include "NetworkSimulator.hpp"

#include <random>
#include <algorithm>


RaftNode::RaftNode(
    int nodeId,
    std::shared_ptr<NetworkSimulator> network
)
{
    id = nodeId;
    net = network;

    log.push_back({0, "INITIAL"});

    resetElectionTimeout();

    lastHeartbeatTime =
        std::chrono::steady_clock::now();
}


void RaftNode::resetElectionTimeout()
{
    std::random_device rd;
    std::mt19937 gen(rd());

    std::uniform_int_distribution<int> dist(
        300,
        700
    );

    electionTimeout =
        std::chrono::milliseconds(
            dist(gen)
        );
}


void RaftNode::start()
{
    std::thread(
        &RaftNode::runLoop,
        this
    ).detach();
}


// ======================
// Vote RPC
// ======================

RequestVoteReply RaftNode::handleRequestVote(
    RequestVoteArgs args
)
{
    std::lock_guard<std::mutex> lock(nodeMtx);


    if(args.term > currentTerm)
    {
        currentTerm = args.term;
        role = Role::Follower;
        votedFor = -1;
    }


    bool granted=false;


    if(
        args.term == currentTerm &&
        (
            votedFor==-1 ||
            votedFor==args.candidateId
        )
    )
    {
        votedFor=args.candidateId;

        granted=true;

        lastHeartbeatTime =
            std::chrono::steady_clock::now();


        std::cout
        << "[Node "
        << id
        << "] voted for Node "
        << args.candidateId
        << "\n";
    }


    return {
        currentTerm,
        granted
    };
}



// ======================
// AppendEntries RPC
// ======================

AppendEntriesReply RaftNode::handleAppendEntries(
    AppendEntriesArgs args
)
{

    std::lock_guard<std::mutex> lock(nodeMtx);


    if(args.term >= currentTerm)
    {
        currentTerm=args.term;

        role=Role::Follower;


        lastHeartbeatTime =
            std::chrono::steady_clock::now();


        return {
            currentTerm,
            true
        };
    }


    return {
        currentTerm,
        false
    };
}




void RaftNode::applyLogs()
{

    while(lastApplied < commitIndex)
    {

        lastApplied++;

        std::cout
        << "[STATE MACHINE] Node "
        << id
        << " applied "
        << log[lastApplied].command
        << "\n";

    }

}



// ======================
// Main background thread
// ======================

void RaftNode::runLoop()
{

    while(alive)
    {

        std::this_thread::sleep_for(
            std::chrono::milliseconds(50)
        );


        auto now =
        std::chrono::steady_clock::now();



        auto elapsed =
        std::chrono::duration_cast
        <
        std::chrono::milliseconds
        >
        (
            now-lastHeartbeatTime
        );


        if(role==Role::Leader)
        {

            sendHeartbeats();


            std::this_thread::sleep_for(
                std::chrono::milliseconds(150)
            );

        }


        else if(
            elapsed >= electionTimeout
        )
        {

            startElection();

        }

    }

}



// ======================
// Leader Election
// ======================

void RaftNode::startElection()
{

    std::lock_guard<std::mutex> lock(nodeMtx);


    role=Role::Candidate;

    currentTerm++;


    votedFor=id;


    resetElectionTimeout();


    lastHeartbeatTime =
        std::chrono::steady_clock::now();



    int votes=1;


    std::cout
    << "\n[Node "
    << id
    << "] started election\n";



    RequestVoteArgs args
    {
        currentTerm,
        id,
        (int)log.size()-1,
        log.back().term
    };



    for(
        int i=0;
        i<(int)net->nodes.size();
        i++
    )
    {

        if(i==id)
            continue;


        auto reply =
        net->sendRequestVote(
            i,
            args
        );


        if(reply.voteGranted)
            votes++;

    }



    if(
        votes >
        (int)net->nodes.size()/2
    )
    {

        role=Role::Leader;


        std::cout
        <<
        "\n==============================\n";

        std::cout
        << "NODE "
        << id
        << " ELECTED AS LEADER\n";

        std::cout
        <<
        "==============================\n";


        for(
            int i=0;
            i<(int)net->nodes.size();
            i++
        )
        {

            nextIndex[i]=log.size();

            matchIndex[i]=0;

        }


        sendHeartbeats();

    }

}



// ======================
// Heartbeats
// ======================


void RaftNode::sendHeartbeats()
{

    for(
        int i=0;
        i<(int)net->nodes.size();
        i++
    )
    {

        if(i==id)
            continue;


        AppendEntriesArgs args;


        args.term=currentTerm;

        args.leaderId=id;

        args.prevLogIndex=0;

        args.prevLogTerm=0;

        args.leaderCommit=commitIndex;



        net->sendAppendEntries(
            i,
            args
        );

    }

}