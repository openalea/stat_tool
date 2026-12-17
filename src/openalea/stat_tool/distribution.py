#!/usr/bin/env python
#-*- coding: utf-8 -*-
"""Distributions

.. topic:: distribution.py summary

    Provides standard distributions

    :Code status: mature
    :Documentation status: to be completed
    :Author: Thomas Cokelaer <Thomas.Cokelaer@sophia.inria.fr>

    :Revision: $Id$
"""
__version__ = "$Id$"

from . import interface
from . import error

from openalea.stat_tool._stat_tool import *

from openalea.stat_tool._stat_tool import (
    _DiscreteParametricModel,
    _DiscreteDistributionData,
    _Distribution,
    _Histogram,
    _ContinuousParametric,
    _ContinuousParametricModel,
    _ContinuousDistributionData,
    I_DEFAULT,
    D_DEFAULT,
    D_INF,
    MAX_DIFF_BOUND,
    MAX_MEAN,
    VariableType,
    VariableTypeBis,
    RestorationAlgorithm,
    _SetSeed
)

_SetSeedInstance = _SetSeed()
set_seed = _SetSeedInstance.set_seed

from .enums import (distribution_identifier_type,
                    continuous_distribution_identifier_type,
                    angle_unit
)

__all__ = ["_Distribution",
           "_DiscreteParametricModel",
           "ContinuousDistribution",
           "_ContinuousParametricModel",
           "_Histogram",
           "_ContinuousDistributionData",
           "Distribution",
           "Binomial",
           "Poisson",
           "Uniform",
           "NegativeBinomial",
           "Multinomial",
           "ToHistogram",
           "ToDistribution",
           "set_seed"]

def Distribution(utype, *args):
    """
    Construction of a parametric discrete distribution (either binomial,
    Poisson, negative binomial or uniform) from the name and the parameters
    of the distribution or from an ASCII file.

    A supplementary shift parameter (argument inf_bound) is required with
    respect to the usual definitions of these discrete distributions.
    Constraints over parameters are given in the file syntax corresponding
    to the type distribution(cf. File Syntax).

    :Parameters:
      * `inf_bound` (int) : lower bound to the range of possible values
        (shift parameter),
      * `sup_bound` (int) : upper bound to the range of possible values \
      (only relevant for binomial or uniform distributions),
      * `param` (int, real) : parameter of either the Poisson distribution or \
      the negative binomial distribution.
      * `proba` (int, float) : probability of success \
      (only relevant for binomial or negative binomial distributions),
      * `file_name` (string).

      .. note:: the names of the parametric discrete distributions can be
        summarized by their first letters:

        * "B" ("BINOMIAL"),
        * "P" ("POISSON"),
        * "NB" ("NEGATIVE_BINOMIAL"),
        * "U" ("UNIFORM"),
        * "M" ("MULTINOMIAL"),


    :Returns:
        If the construction succeeds, an object of type distribution is
        returned, otherwise no object is returned.

    :Examples:

    .. doctest::
        :options: +SKIP

        >>> Distribution("BINOMIAL", inf_bound, sup_bound, proba)
        >>> Distribution("POISSON", inf_bound, param)
        >>> Distribution("NEGATIVE_BINOMIAL", inf_bound, param, proba)
        >>> Distribution("UNIFORM", inf_bound, sup_bound)
        >>> Distribution(file_name)

    .. seealso::
        :func:`~openalea.stat_tool.output.Save`,
        :func:`~openalea.stat_tool.estimate.Estimate`
        :func:`~openalea.stat_tool.simulate.Simulate`.
    """
    # Constructor from Filename or Histogram or parametricmodel
    if(len(args) == 0):
        error.CheckType([utype],
                        [[str, _DiscreteDistributionData, _DiscreteParametricModel]],
                        arg_id=[1])
        result =  _DiscreteParametricModel(utype)
    # from parameters
    if len(args)>0:
        error.CheckArgumentsLength(args, 1)
        if utype in ["B",  "BINOMIAL"]:
            result = Binomial(*args)
        elif utype in ["P", "POISSON"]:
            result = Poisson(*args)
        elif utype in ["M", "MULTINOMIAL"]:
            result = Multinomial(*args)
        elif utype in ["NB", "NEGATIVE_BINOMIAL"]:
            result = NegativeBinomial(*args)
        elif utype in ["U", "UNIFORM"]:
            result = Uniform(*args)
        else:
            raise KeyError(" %s not found. Allowed keys are %s" 
                           % (utype, list(distribution_identifier_type.keys())))

    return result


def Binomial(inf_bound, sup_bound=I_DEFAULT, 
             proba=D_DEFAULT):
    """
    Construction of a binomial distribution

    :param float inf_bound: lower bound to the range of possible values    (shift parameter)
    :param float sup_bound: upper bound to the range of possible values
    :param float proba: probability of `success`

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import Binomial
        b = Binomial(0,10,0.5)
        b.plot(legend_size=8)

    """
    # todo: seg fault when passing -1 as first arguments if there
    # is no assert here below
    # memory leak ?
    # todo:  returns error if ((inf_bound < min_inf_bound) ||
    # (inf_bound > MAX_INF_BOUND)) {

    error.CheckType([inf_bound, sup_bound, proba], [int, int, [int, float]])
    assert inf_bound >= 0
    assert inf_bound < sup_bound
    assert (sup_bound - inf_bound) <= MAX_DIFF_BOUND
    assert proba <= 1. and proba > 0

    param = D_DEFAULT

    return(_DiscreteParametricModel(BINOMIAL.real,
        inf_bound, sup_bound, param, proba))

def Poisson(inf_bound, param=D_DEFAULT):
    """
    Construction of a Poisson distribution

    :Parameters:
      * `inf_bound` (int) : lower bound to the range of possible values
        (shift parameter)
      * `param` (int, float) : parameter of the Poisson distribution
    
    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import Poisson
        b = Poisson(1,1.5)
        b.plot(legend_size=8)
    """

    assert inf_bound >= 0
    assert param > inf_bound
    assert param > 0. and param < MAX_MEAN

    sup_bound = I_DEFAULT
    proba = D_DEFAULT

    return _DiscreteParametricModel(POISSON, 
        inf_bound, sup_bound, param, proba)


def NegativeBinomial(inf_bound, param=D_DEFAULT,
                     proba=D_DEFAULT):
    r"""
    Construction of a negative binomial distribution
    The negative binomial distribution has the following parameterization:
    
    .. math::
        P(X-inf\_bound=i) = \frac{\Gamma(param+i)}{i! \Gamma(param)} p^{param} (1-p)^i

    :Parameters:
      * inf_bound (int) : lower bound to the range of possible values
        (shift parameter)
      * param (int, float) : parameter of the Negative Binomial distribution
      * proba (int, float) : probability of 'success'

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import NegativeBinomial
        b = NegativeBinomial(1,2,.5)
        b.plot(legend_size=12)

    """

    # Check parameters
    assert inf_bound >= 0
    assert param > 0
    assert proba <= 1. and proba > 0
    assert (param * (1. - proba) / proba) <= MAX_MEAN

    sup_bound = I_DEFAULT

    return _DiscreteParametricModel(NEGATIVE_BINOMIAL,
        inf_bound, sup_bound, param, proba)


def Uniform(inf_bound, sup_bound=I_DEFAULT):
    """
    Construction of a uniform distribution

    :Parameters:
      * inf_bound (int) : lower bound to the range of possible values
        (shift parameter)
      * sup_bound (int) : upper bound to the range of possible values

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import Uniform
        b = Uniform(1,10)
        b.plot(legend_size=8)

    """

    # Check parameters
    #todo:  returns error if ((inf_bound < min_inf_bound) ||
    # (inf_bound > MAX_INF_BOUND)) {
    assert inf_bound >= 0
    assert sup_bound >= 0
    assert inf_bound <= sup_bound
    assert (sup_bound - inf_bound) < MAX_DIFF_BOUND

    param = D_DEFAULT
    proba = D_DEFAULT
    cumul_threshold = CUMUL_THRESHOLD
    return _DiscreteParametricModel(UNIFORM,
        inf_bound, sup_bound, param, proba, cumul_threshold)


def Multinomial(probabilities):
    r"""
    
    Construction of a categorical distribution.
    A categorical distribution is implemented as a particular case 
    of the multinomial distribution :math:`{\mathcal{M}}(1; p_1, \ldots, p_K)`

    :Parameters:
      * probabilities (list): list of probabilities :math:`p_1,\ldots,p_K`

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import Multinomial
        m = Multinomial([0.1, 0.6, .3])
        from openalea.stat_tool import Histogram
        Histogram([m.simulation() for i in range(100)]).plot()
    """

    return _Distribution(probabilities)

# Extend _DiscreteParametricModel
interface.extend_class( _DiscreteParametricModel, interface.StatInterface)

# Extend _ContinuousParametricModel
interface.extend_class( _ContinuousParametricModel, interface.StatInterface)

# Extend _ContinuousDistributionData
interface.extend_class( _ContinuousDistributionData, interface.StatInterface)

# Cast Functions


def ToDistribution(histo):
    """ Cast an object of type `_DiscreteDistributionData` into an object
    of type `_Distribution`.

    :Parameters:
      * `histo` (DiscreteDistributionData)

    :Returns:
        If the object histo contains a 'model' part, an object
        of type `_Distribution` is returned, otherwise no object
        is returned.

    :Examples:

    .. doctest::
        :options: +SKIP

        >>> ToDistribution(histo)

    .. seealso::
        :func:`~openalea.stat_tool.distribution.ToHistogram`
    """
    return histo.extract_model()


def ToHistogram(dist):
    """Cast an object of type `_Distribution` into an object of
    type `_DiscreteDistributionData`.

    :Parameters:
      * dist (distribution).

    :Returns:
        If the object dist contains a 'data' part, an object of
        type `_DiscreteDistributionData` is returned, otherwise no object
        is returned.

    :Examples:

    .. doctest::
        :options: +SKIP

        >>> ToHistogram(dist)

    .. seealso::
        :func:`~openalea.stat_tool.distribution.ToDistribution`
    """
    return dist.extract_data()


def ContinuousDistribution(utype, *args):
    """
    Construction of a parametric continuous distribution (either Gamma,
    Inverse Gaussian, Gaussian, Von Mises or zero-inflated Gamma 
    from the name and the parameters of the distribution.

    :Parameters:
      * `utype`: name of the distribution (str) or instance

      .. note:: the names of the parametric continuous distributions can be
        summarized by their first letters:

        * "GM" (GAMMA)
        * "IGS" (INVERSE_GAUSSIAN)
        * "GS", (GAUSSIAN)
        * "VM", (VON_MISES)
        * "ZIG", (ZERO_INFLATED_GAMMA)

    :Returns:
        If the construction succeeds, an object of type ContinuousDistribution 
        is returned, otherwise no object is returned.

    :Examples:

    .. doctest::
        :options: +SKIP

        >>> ContinuousDistribution("GAUSSIAN", mean, variance)

    .. seealso::
        :func:`~openalea.stat_tool.output.Save`,
        :func:`~openalea.stat_tool.estimate.Estimate`
        :func:`~openalea.stat_tool.simulate.Simulate`.
    """
    # Constructor from ContinuousDistribution
    if(len(args) == 0):
        error.CheckType([utype],
                        [[str, _ContinuousParametric]],
                        arg_id=[1])
        result =  _ContinuousParametric(utype)
    # from parameters
    if len(args)>0:
        error.CheckArgumentsLength(args, 1)
        if utype in ["GM",  "GAMMA"]:
            result = Gamma(*args)
        elif utype in ["GS", "GAUSSIAN"]:
            result = Gaussian(*args)
        elif utype in ["IGS", "INVERSE_GAUSSIAN"]:
            result = InverseGaussian(*args)
        elif utype in ["VM", "VON_MISES"]:
            result = VonMises(*args)
        elif utype in ["ZIG", "ZERO_INFLATED_GAMMA"]:
            result = ZeroInflatedGamma(*args)
        else:
            raise KeyError(" %s not found. Allowed keys are %s" 
                           % (utype, list(distribution_identifier_type.keys())))

    return result


def Gamma(shape=1., scale=1.):
    """
    Construction of a Gamma distribution

    :param float shape: shape parameter
    :param float scale: scale parameter

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import Gamma
        g = Gamma(0.2, 1.3)
        g.plot(legend_size=8)

    """

    shape = float(shape)
    stdscale = float(scale)
    assert scale > 0

    return(_ContinuousParametricModel(GAMMA.real,
        shape, scale, 0., angle_unit["RADIAN"]))

def Gaussian(mean=0., std=1.):
    """
    Construction of a Gaussian distribution

    :param float mean: mean
    :param float std: standard deviation

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import Gaussian
        g = Gaussian(-3,10)
        g.plot(legend_size=8)

    """

    mean = float(mean)
    std = float(std)
    assert std > 0

    return(_ContinuousParametricModel(GAUSSIAN.real,
        mean, std, 0., angle_unit["RADIAN"]))


def InverseGaussian(location=0., scale=1.):
    """
    Construction of an Inverse Gaussian distribution

    :param float location: location parameter
    :param float scale: scale parameter

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import InverseGaussian
        g = InverseGaussian(1,10)
        g.plot(legend_size=8)

    """

    location = float(location)
    scale = float(scale)
    if (location <= 0):
        raise ValueError("Bad parameter: " + str(location) + "; should be > 0")

    if (scale <= 0):
        raise ValueError("Bad parameter: " + str(scale) + "; should be > 0")
    
    return(_ContinuousParametricModel(INVERSE_GAUSSIAN.real,
        location, scale, 0., angle_unit["RADIAN"]))


def VonMises(location=0., dispersion=1., unit="RADIAN"):
    """
    Construction of a von Mises distribution

    :param float location: parameter
    :param float std: dispersion parameter
    :param str unit: unit ("RADIAN" or "DEGREE")

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import VonMises
        g = VonMises(-3,10)
        g.plot(legend_size=8)

    """

    location = float(location)
    dispersion = float(dispersion)
    assert dispersion > 0
    error.CheckValue([unit], [list(angle_unit.keys())])

    return(_ContinuousParametricModel(VON_MISES.real,
        location, dispersion, 0., angle_unit[unit]))


def ZeroInflatedGamma(shape=1., scale=1., zero_probability=0.):
    """
    Construction of a Gamma distribution

    :param float shape: shape parameter
    :param float scale: scale parameter
    :param float zer_probability: probability mass in 0

    .. plot::
        :width: 50%
        :include-source:

        from openalea.stat_tool.distribution import ZeroInflatedGamma
        g = ZeroInflatedGamma(0.2, 1.3, 0.2)
        g.plot(legend_size=8)

    """

    shape = float(shape)
    scale = float(scale)
    assert scale > 0
    error.CheckType([zero_probability], [float])
    if (zero_probability > 1) or (zero_probability < 0):
        raise ValueError("Bad probability: " + str(zero_probability))

    return(_ContinuousParametricModel(ZERO_INFLATED_GAMMA.real,
        shape, scale, zero_probability, angle_unit["RADIAN"]))
