#pragma once

#include <iostream>
#include <vector>
#include <string>
#include <thread>
#include <mutex>
#include <chrono>
#include <map>
#include <memory>


enum class Role 
{
    Follower,
    Candidate,
    Leader
};


struct LogEntry 
{
    int term;
    std::string command;
};


struct RequestVoteArgs 
{
    int term;
    int candidateId;
    int lastLogIndex;
    int lastLogTerm;
};


struct RequestVoteReply 
{
    int term;
    bool voteGranted;
};


struct AppendEntriesArgs 
{
    int term;
    int leaderId;
    int prevLogIndex;
    int prevLogTerm;

    std::vector<LogEntry> entries;

    int leaderCommit;
};


struct AppendEntriesReply 
{
    int term;
    bool success;
};


class NetworkSimulator;


class RaftNode : public std::enable_shared_from_this<RaftNode>
{

public:

    int id;

    int currentTerm = 0;

    int votedFor = -1;

    Role role = Role::Follower;


    std::vector<LogEntry> log;

    int commitIndex = 0;

    int lastApplied = 0;


    std::map<int,int> nextIndex;

    std::map<int,int> matchIndex;


    std::shared_ptr<NetworkSimulator> net;


    std::mutex nodeMtx;


    bool alive=true;


    std::chrono::steady_clock::time_point lastHeartbeatTime;

    std::chrono::milliseconds electionTimeout;



    RaftNode(
        int id,
        std::shared_ptr<NetworkSimulator> network
    );


    void start();

    void resetElectionTimeout();


    RequestVoteReply handleRequestVote(
        RequestVoteArgs args
    );


    AppendEntriesReply handleAppendEntries(
        AppendEntriesArgs args
    );


    void applyLogs();


    void runLoop();

    void startElection();

    void sendHeartbeats();

};