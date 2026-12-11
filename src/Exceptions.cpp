#include "Exceptions.h"

#include<utility>
//mutam string ul primit in membru in loc sa il copiem inca odata
SimException:: SimException(std::string message): message_(std::move(message)){}

const char* SimException:: what() const noexcept {
    return message_.c_str();
}

InvalidJobException::InvalidJobException(const
    std::string& details):SimException("Job Invalid: "+ details){}

JobTooBigExceptions::JobTooBigException(const std::string&jobName, const int needed, const int available)
    :SimException("Jobul '" + JobName + "' cere " + std::to_string(needed)
        +" GPU uri, dar clusterul are doar " + std::to_string(available)){}

DuplicateJobException::DuplicateJobException(const std::string& jobName)
    : SimException("Exista deja un job cu numele '" + jobName + "'"){}

InvalidInputException::InvalidInputException(const std::string& details)
    :SimException("Input invalid: "+ details){}
