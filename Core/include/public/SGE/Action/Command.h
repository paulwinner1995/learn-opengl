#pragma once

namespace sge {
  class ICommand {
  public:
    ICommand() {};
    virtual ~ICommand() {};
    virtual void execute() = 0;
  };
} // namespace sge
