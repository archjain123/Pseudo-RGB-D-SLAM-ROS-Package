# generated from rosidl_generator_py/resource/_idl.py.em
# with input from pseudo_rgbd_slam:msg/OdometryWithQuality.idl
# generated code does not contain a copyright notice


# Import statements for member types

import builtins  # noqa: E402, I100

import math  # noqa: E402, I100

import rosidl_parser.definition  # noqa: E402, I100


class Metaclass_OdometryWithQuality(type):
    """Metaclass of message 'OdometryWithQuality'."""

    _CREATE_ROS_MESSAGE = None
    _CONVERT_FROM_PY = None
    _CONVERT_TO_PY = None
    _DESTROY_ROS_MESSAGE = None
    _TYPE_SUPPORT = None

    __constants = {
    }

    @classmethod
    def __import_type_support__(cls):
        try:
            from rosidl_generator_py import import_type_support
            module = import_type_support('pseudo_rgbd_slam')
        except ImportError:
            import logging
            import traceback
            logger = logging.getLogger(
                'pseudo_rgbd_slam.msg.OdometryWithQuality')
            logger.debug(
                'Failed to import needed modules for type support:\n' +
                traceback.format_exc())
        else:
            cls._CREATE_ROS_MESSAGE = module.create_ros_message_msg__msg__odometry_with_quality
            cls._CONVERT_FROM_PY = module.convert_from_py_msg__msg__odometry_with_quality
            cls._CONVERT_TO_PY = module.convert_to_py_msg__msg__odometry_with_quality
            cls._TYPE_SUPPORT = module.type_support_msg__msg__odometry_with_quality
            cls._DESTROY_ROS_MESSAGE = module.destroy_ros_message_msg__msg__odometry_with_quality

            from nav_msgs.msg import Odometry
            if Odometry.__class__._TYPE_SUPPORT is None:
                Odometry.__class__.__import_type_support__()

            from std_msgs.msg import Header
            if Header.__class__._TYPE_SUPPORT is None:
                Header.__class__.__import_type_support__()

    @classmethod
    def __prepare__(cls, name, bases, **kwargs):
        # list constant names here so that they appear in the help text of
        # the message class under "Data and other attributes defined here:"
        # as well as populate each message instance
        return {
        }


class OdometryWithQuality(metaclass=Metaclass_OdometryWithQuality):
    """Message class 'OdometryWithQuality'."""

    __slots__ = [
        '_header',
        '_odometry',
        '_tracking_quality',
        '_num_tracked_features',
        '_num_keyframes',
        '_imu_available',
        '_imu_gyro_bias_x',
        '_imu_gyro_bias_y',
        '_imu_gyro_bias_z',
        '_scale_initialized',
        '_scale_factor',
    ]

    _fields_and_field_types = {
        'header': 'std_msgs/Header',
        'odometry': 'nav_msgs/Odometry',
        'tracking_quality': 'float',
        'num_tracked_features': 'uint32',
        'num_keyframes': 'uint32',
        'imu_available': 'boolean',
        'imu_gyro_bias_x': 'float',
        'imu_gyro_bias_y': 'float',
        'imu_gyro_bias_z': 'float',
        'scale_initialized': 'boolean',
        'scale_factor': 'float',
    }

    SLOT_TYPES = (
        rosidl_parser.definition.NamespacedType(['std_msgs', 'msg'], 'Header'),  # noqa: E501
        rosidl_parser.definition.NamespacedType(['nav_msgs', 'msg'], 'Odometry'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
        rosidl_parser.definition.BasicType('uint32'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
        rosidl_parser.definition.BasicType('boolean'),  # noqa: E501
        rosidl_parser.definition.BasicType('float'),  # noqa: E501
    )

    def __init__(self, **kwargs):
        assert all('_' + key in self.__slots__ for key in kwargs.keys()), \
            'Invalid arguments passed to constructor: %s' % \
            ', '.join(sorted(k for k in kwargs.keys() if '_' + k not in self.__slots__))
        from std_msgs.msg import Header
        self.header = kwargs.get('header', Header())
        from nav_msgs.msg import Odometry
        self.odometry = kwargs.get('odometry', Odometry())
        self.tracking_quality = kwargs.get('tracking_quality', float())
        self.num_tracked_features = kwargs.get('num_tracked_features', int())
        self.num_keyframes = kwargs.get('num_keyframes', int())
        self.imu_available = kwargs.get('imu_available', bool())
        self.imu_gyro_bias_x = kwargs.get('imu_gyro_bias_x', float())
        self.imu_gyro_bias_y = kwargs.get('imu_gyro_bias_y', float())
        self.imu_gyro_bias_z = kwargs.get('imu_gyro_bias_z', float())
        self.scale_initialized = kwargs.get('scale_initialized', bool())
        self.scale_factor = kwargs.get('scale_factor', float())

    def __repr__(self):
        typename = self.__class__.__module__.split('.')
        typename.pop()
        typename.append(self.__class__.__name__)
        args = []
        for s, t in zip(self.__slots__, self.SLOT_TYPES):
            field = getattr(self, s)
            fieldstr = repr(field)
            # We use Python array type for fields that can be directly stored
            # in them, and "normal" sequences for everything else.  If it is
            # a type that we store in an array, strip off the 'array' portion.
            if (
                isinstance(t, rosidl_parser.definition.AbstractSequence) and
                isinstance(t.value_type, rosidl_parser.definition.BasicType) and
                t.value_type.typename in ['float', 'double', 'int8', 'uint8', 'int16', 'uint16', 'int32', 'uint32', 'int64', 'uint64']
            ):
                if len(field) == 0:
                    fieldstr = '[]'
                else:
                    assert fieldstr.startswith('array(')
                    prefix = "array('X', "
                    suffix = ')'
                    fieldstr = fieldstr[len(prefix):-len(suffix)]
            args.append(s[1:] + '=' + fieldstr)
        return '%s(%s)' % ('.'.join(typename), ', '.join(args))

    def __eq__(self, other):
        if not isinstance(other, self.__class__):
            return False
        if self.header != other.header:
            return False
        if self.odometry != other.odometry:
            return False
        if self.tracking_quality != other.tracking_quality:
            return False
        if self.num_tracked_features != other.num_tracked_features:
            return False
        if self.num_keyframes != other.num_keyframes:
            return False
        if self.imu_available != other.imu_available:
            return False
        if self.imu_gyro_bias_x != other.imu_gyro_bias_x:
            return False
        if self.imu_gyro_bias_y != other.imu_gyro_bias_y:
            return False
        if self.imu_gyro_bias_z != other.imu_gyro_bias_z:
            return False
        if self.scale_initialized != other.scale_initialized:
            return False
        if self.scale_factor != other.scale_factor:
            return False
        return True

    @classmethod
    def get_fields_and_field_types(cls):
        from copy import copy
        return copy(cls._fields_and_field_types)

    @builtins.property
    def header(self):
        """Message field 'header'."""
        return self._header

    @header.setter
    def header(self, value):
        if __debug__:
            from std_msgs.msg import Header
            assert \
                isinstance(value, Header), \
                "The 'header' field must be a sub message of type 'Header'"
        self._header = value

    @builtins.property
    def odometry(self):
        """Message field 'odometry'."""
        return self._odometry

    @odometry.setter
    def odometry(self, value):
        if __debug__:
            from nav_msgs.msg import Odometry
            assert \
                isinstance(value, Odometry), \
                "The 'odometry' field must be a sub message of type 'Odometry'"
        self._odometry = value

    @builtins.property
    def tracking_quality(self):
        """Message field 'tracking_quality'."""
        return self._tracking_quality

    @tracking_quality.setter
    def tracking_quality(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'tracking_quality' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'tracking_quality' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._tracking_quality = value

    @builtins.property
    def num_tracked_features(self):
        """Message field 'num_tracked_features'."""
        return self._num_tracked_features

    @num_tracked_features.setter
    def num_tracked_features(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'num_tracked_features' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'num_tracked_features' field must be an unsigned integer in [0, 4294967295]"
        self._num_tracked_features = value

    @builtins.property
    def num_keyframes(self):
        """Message field 'num_keyframes'."""
        return self._num_keyframes

    @num_keyframes.setter
    def num_keyframes(self, value):
        if __debug__:
            assert \
                isinstance(value, int), \
                "The 'num_keyframes' field must be of type 'int'"
            assert value >= 0 and value < 4294967296, \
                "The 'num_keyframes' field must be an unsigned integer in [0, 4294967295]"
        self._num_keyframes = value

    @builtins.property
    def imu_available(self):
        """Message field 'imu_available'."""
        return self._imu_available

    @imu_available.setter
    def imu_available(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'imu_available' field must be of type 'bool'"
        self._imu_available = value

    @builtins.property
    def imu_gyro_bias_x(self):
        """Message field 'imu_gyro_bias_x'."""
        return self._imu_gyro_bias_x

    @imu_gyro_bias_x.setter
    def imu_gyro_bias_x(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'imu_gyro_bias_x' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'imu_gyro_bias_x' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._imu_gyro_bias_x = value

    @builtins.property
    def imu_gyro_bias_y(self):
        """Message field 'imu_gyro_bias_y'."""
        return self._imu_gyro_bias_y

    @imu_gyro_bias_y.setter
    def imu_gyro_bias_y(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'imu_gyro_bias_y' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'imu_gyro_bias_y' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._imu_gyro_bias_y = value

    @builtins.property
    def imu_gyro_bias_z(self):
        """Message field 'imu_gyro_bias_z'."""
        return self._imu_gyro_bias_z

    @imu_gyro_bias_z.setter
    def imu_gyro_bias_z(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'imu_gyro_bias_z' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'imu_gyro_bias_z' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._imu_gyro_bias_z = value

    @builtins.property
    def scale_initialized(self):
        """Message field 'scale_initialized'."""
        return self._scale_initialized

    @scale_initialized.setter
    def scale_initialized(self, value):
        if __debug__:
            assert \
                isinstance(value, bool), \
                "The 'scale_initialized' field must be of type 'bool'"
        self._scale_initialized = value

    @builtins.property
    def scale_factor(self):
        """Message field 'scale_factor'."""
        return self._scale_factor

    @scale_factor.setter
    def scale_factor(self, value):
        if __debug__:
            assert \
                isinstance(value, float), \
                "The 'scale_factor' field must be of type 'float'"
            assert not (value < -3.402823466e+38 or value > 3.402823466e+38) or math.isinf(value), \
                "The 'scale_factor' field must be a float in [-3.402823466e+38, 3.402823466e+38]"
        self._scale_factor = value
