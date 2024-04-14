#ifndef __COMMAND_H__
#define __COMMAND_H__

class ICommand {
public:
  ICommand(){};
  virtual ~ICommand(){};
  virtual void execute() = 0;
};

#endif
