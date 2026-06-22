#pragma once

#include <vector>
#include <memory>

#include "RaftNode.hpp"


class NetworkSimulator
{

public:

    std::vector<std::shared_ptr<RaftNode>> nodes;


    void registerNode(
        std::shared_ptr<RaftNode> node
    );


    RequestVoteReply sendRequestVote(
        int targetId,
        RequestVoteArgs args
    );


    AppendEntriesReply sendAppendEntries(
        int targetId,
        AppendEntriesArgs args
    );

};