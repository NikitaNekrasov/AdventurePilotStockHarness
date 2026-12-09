from opendbc.car import get_safety_config, scale_rot_inertia_per_mass, scale_tire_stiffness_per_mass, structs
from opendbc.car.interfaces import CarInterfaceBase
from opendbc.car.rivian.carcontroller import CarController
from opendbc.car.rivian.carstate import CarState
from opendbc.car.rivian.radar_interface import RadarInterface
from opendbc.car.rivian.values import CAR, R1T_WHEELBASE, RivianFlags, RivianSafetyFlags, is_r1t
from opendbc.sunnypilot.car.rivian.values import RivianFlagsSP


class CarInterface(CarInterfaceBase):
  CarState = CarState
  CarController = CarController
  RadarInterface = RadarInterface

  @staticmethod
  def _get_params(ret: structs.CarParams, candidate, fingerprint, car_fw, alpha_long, is_release, docs) -> structs.CarParams:
    ret.brand = "rivian"

    ret.safetyConfigs = [get_safety_config(structs.CarParams.SafetyModel.rivian)]

    # GEN2 (2025+) doesn't have SCCM_WheelTouch on the bus
    if 0x321 not in fingerprint[0]:
      ret.flags |= RivianFlags.GEN2.value

    ret.steerActuatorDelay = 0.15
    ret.steerLimitTimer = 0.4
    CarInterfaceBase.configure_torque_tune(candidate, ret.lateralTuning)

    ret.steerControlType = structs.CarParams.SteerControlType.torque
    # Radar tracks are native on panda bus 1, which the stock harness already connects (the same
    # bus as the ADAS parser). Only the park-bus _Fwd messages (wheel buttons, blindspot) need
    # the longitudinal upgrade module, so radar is always available.
    ret.radarUnavailable = False

    ret.alphaLongitudinalAvailable = False
    # Stock-harness longitudinal: openpilot always owns longitudinal control on Rivian. There is no
    # longitudinal upgrade-module (harness) check and no alpha-longitudinal opt-in: the panda sends
    # ACM_longitudinalRequest itself, and the set speed comes from the stalk/model, not from the
    # upgrade module's wheel buttons.
    ret.openpilotLongitudinalControl = True
    ret.safetyConfigs[0].safetyParam |= RivianSafetyFlags.LONG_CONTROL.value

    # Measured command->aEgo lag = 0.26-0.38 s (xcorr across routes c17ea97d 0000000b/00000002, corr 0.98;
    # tools plant_tracking.py). 0.2 was UNDER the plant delay, so the planner under-anticipated the VDM ->
    # commands land ~0.1 s late, which reads as "slow to react" on lead-brake and sluggish on resume. Set to
    # 0.3 to match the measured lag so the command leads the plant correctly. Drop toward 0.25 if it overshoots.
    ret.longitudinalActuatorDelay = 0.3
    # vEgoStopping is NOT settable any more: commaai df1663c58d ("the one true car.capnp") moved it into
    # the deprecated block, so assigning it raises at car init (capnp "struct has no such member"). AP had
    # it at 0.25 vs the old 0.5 default; the stop transition is upstream's now. If the truck starts easing
    # off the brake too early on a stop, that is where it went.
    ret.stopAccel = -0.2
    # kp intentionally left at default (0): a proportional term on (a_target - aEgo) amplifies the noisy
    # low-speed aEgo (d/dt of wheel-speed vEgo) into a ~12 Hz command dither ("stutter"), and it only
    # marginally corrected the VDM's decel bias anyway. That bias is now cancelled deterministically by a
    # speed-scheduled feedforward at the actuator (see CarControllerParams.ACCEL_FF_DRAG_* / carcontroller).
    # ki=0.2 still cleans up any steady-state residual, noise-free.
    ret.longitudinalTuning.kiBP = [0.]
    ret.longitudinalTuning.kiV = [0.2]

    return ret

  @staticmethod
  def _get_params_sp(stock_cp: structs.CarParams, ret: structs.CarParamsSP, candidate, fingerprint: dict[int, dict[int, int]],
                     car_fw: list[structs.CarParams.CarFw], alpha_long: bool, is_release_sp: bool, docs: bool) -> structs.CarParamsSP:
    # The VIN is only known here, after get_params. Set the R1T's own wheelbase and everything derived from it
    # the way get_params does. The panda and get_safety_CP never see a VIN, so they stay on 3.08 m together.
    if is_r1t(stock_cp.carVin):
      stock_cp.wheelbase = R1T_WHEELBASE
      stock_cp.centerToFront = stock_cp.wheelbase * CAR.RIVIAN_R1.config.specs.centerToFrontRatio
      stock_cp.rotationalInertiaPerMass = scale_rot_inertia_per_mass(stock_cp.wheelbase)
      stock_cp.tireStiffnessFrontPerMass, stock_cp.tireStiffnessRearPerMass = scale_tire_stiffness_per_mass(stock_cp.wheelbase,
                                                                                     stock_cp.centerToFront,
                                                                                     stock_cp.tireStiffnessFactor)

    # The upgrade module (0x131a on bus 1) now only marks that the alt bus is present, which the
    # blindspot indicators are read from. Longitudinal control and radar are unconditional
    # (see _get_params) and do not depend on it, on alpha_long, or on the module's wheel buttons.
    if 0x131a in fingerprint[1]:
      ret.flags |= RivianFlagsSP.LONGITUDINAL_HARNESS_UPGRADE.value

    return ret
