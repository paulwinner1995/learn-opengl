#pragma once

namespace sge {
  class ICommand {
  public:
    ICommand()             = default;
    virtual ~ICommand()    = default;
    virtual void execute() = 0;
  };
} // namespace sge
