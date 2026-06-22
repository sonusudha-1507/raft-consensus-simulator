#include "NetworkSimulator.hpp"


void NetworkSimulator::registerNode(
    std::shared_ptr<RaftNode> node
)
{
    nodes.push_back(node);
}



RequestVoteReply NetworkSimulator::sendRequestVote(
    int targetId,
    RequestVoteArgs args
)
{

    if(!nodes[targetId]->alive)
    {
        return {args.term,false};
    }


    return nodes[targetId]
        ->handleRequestVote(args);

}




AppendEntriesReply NetworkSimulator::sendAppendEntries(
    int targetId,
    AppendEntriesArgs args
)
{

    if(!nodes[targetId]->alive)
    {
        return {args.term,false};
    }


    return nodes[targetId]
        ->handleAppendEntries(args);

}