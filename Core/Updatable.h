#pragma once

class FrameHandler;

class Updatable {
  friend FrameHandler;

public:
  bool mIsActive = true;

private:
  virtual void update() = 0;
};
