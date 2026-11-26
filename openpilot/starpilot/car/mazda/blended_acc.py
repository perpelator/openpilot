"""Mazda Blended ACC: stock ACC drives longitudinal unless openpilot's effective experimental mode is active.

The TI2 fork read the legacy CEStatus param from /dev/shm; 7.0 publishes the effective mode (including
Conditional Experimental Mode decisions) as selfdriveState.experimentalMode, which this input polls.
"""
import time

from openpilot.cereal import messaging

MAX_AGE_NS = 500_000_000  # selfdriveState is 100 Hz; fall back to stock ACC if it goes stale


class BlendedAccInput:
  def __init__(self, sm=None, clock=time.monotonic_ns):
    self.sm = sm if sm is not None else messaging.SubMaster(['selfdriveState'])
    self.clock = clock
    self.experimental = False
    self.received_ns = None

  def experimental_active(self) -> bool:
    self.sm.update(0)
    now = self.clock()
    if self.sm.updated['selfdriveState']:
      self.experimental = bool(self.sm['selfdriveState'].experimentalMode) and self.sm.valid['selfdriveState']
      self.received_ns = now
    if self.received_ns is None or now - self.received_ns > MAX_AGE_NS:
      return False
    return self.experimental
