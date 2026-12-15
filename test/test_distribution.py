# -*- coding: utf-8 -*-
"""Distribution tests"""

__version__ = "$Id$"

try:
    from .tools import DISABLE_PLOT, interface
    from .tools import robust_path as get_shared_data
except ImportError:
    from tools import DISABLE_PLOT, interface
    from tools import robust_path as get_shared_data


from openalea.stat_tool._stat_tool import (
    _DiscreteParametricModel,
    _ContinuousParametric,
    _ContinuousParametricModel,
    _ContinuousDistributionData    
    )

from openalea.stat_tool import (
    Estimate,
    enums
)

from openalea.stat_tool.distribution import (
    Binomial,
    Distribution,
    Multinomial,
    NegativeBinomial,
    Poisson,
    ToDistribution,
    ToHistogram,
    Uniform,
    ContinuousDistribution,
    Gaussian,
    set_seed,
)
from openalea.stat_tool.histogram import Histogram, ContinuousHistogram

import pytest

@pytest.fixture
def data():
    d1 = Binomial(0, 10, 0.5)
    d2 = Distribution("BINOMIAL", 0, 10, 0.5)
    assert d1 == d2
    return d1

@pytest.fixture
def myi(data):
    return interface(data, "data/distribution1.dist", Distribution)

@pytest.fixture
def myicontinuous():
    m = _ContinuousParametricModel(2, -3., 10., 0., enums.angle_unit["RADIAN"])
    assert m
    return interface(m, "data/continuous1.dist", _ContinuousParametricModel)

def test_constructor_from_file(myicontinuous):
    myicontinuous.constructor_from_file()

def test_constructor_from_file_failure(myicontinuous):
    myicontinuous.constructor_from_file_failure()

def test_display(myicontinuous):
    myicontinuous.display()
    myicontinuous.display_versus_ascii_write()
    myicontinuous.display_versus_str()

def test_plot(myicontinuous):
    myicontinuous.plot()

def test_save(myicontinuous):
    myicontinuous.save()

def test_plot_write(myicontinuous):
    myicontinuous.plot_write()

def test_file_ascii_write(myicontinuous):
    myicontinuous.file_ascii_write()

def test_spreadsheet_write(myicontinuous):
    myicontinuous.spreadsheet_write()

def test_print(myicontinuous):
    myicontinuous.print_data()

def test_constructors():
    h = Histogram([1, 2, 3, 4, 5, 6, 1, 2, 3])
    assert h

    # from histogram
    dist = Distribution(h)
    assert dist

    # from parametric model
    pm = _DiscreteParametricModel(h)
    dist = Distribution(pm)
    assert dist

def test_constructor_failure():
    try:
        _h = Distribution("Whatever", 1, 1)
        assert False
    except KeyError:
        assert True

def test_print(myi):
    myi.print_data()

def test_display(myi):
    myi.display()
    myi.display_versus_ascii_write()
    myi.display_versus_str()

def test_plot(myi):
    myi.plot()

def test_save(myi):
    myi.save()

def test_plot_write(myi):
    myi.plot_write()

def test_file_ascii_write(myi):
    myi.file_ascii_write()

def test_spreadsheet_write(myi):
    myi.spreadsheet_write()

def test_simulate(myi):
    myi.simulate()

def test_survival_ascii_write(myi):
    myi.survival_ascii_write()

def test_survival_spreadsheet_write(myi):
    myi.survival_spreadsheet_write()

def test_extract_data(myi):
    s = myi.simulate()
    e = s.estimate_parametric("B")
    d = e.extract_data()
    assert d
    _eprime = Estimate(s, "Binomial")

def test_truncate(data):
    # todo:find a test
    s = data
    _res = s.truncate(4)


class TestDistribution:
    """Test the distribution (Uniform, Binomial, ...)

    test the sup_bound, inf_bound, probability, parameter,ident

    test the ToDistribution and ToHistogram
    """
    def test_to_histogram(self):
        set_seed(0)
        d = Distribution("NEGATIVE_BINOMIAL", 0, 1, 0.5)
        h = d.simulate(1000)
        d2 = ToDistribution(h)
        assert h and d2

        h2 = ToHistogram(d2)
        assert h2
        assert h == h2

    def test_uniform(self):
        set_seed(0)
        d = Distribution("UNIFORM", 0, 10)
        s = d.simulate(1000)
        assert list(s)
        import numpy as np

        assert np.sum(s) == 1000
        assert d.get_sup_bound == 10
        assert d.get_inf_bound == 0
        assert d.get_probability == -1
        assert d.get_parameter == -1
        from openalea.stat_tool.enums import distribution_identifier_type as dist_type

        assert dist_type["UNIFORM"] == d.get_ident()

        d = Uniform(0, 10)
        s = d.simulate(1000)
        assert list(s)
        assert np.sum(s) == 1000

        m = d.simulate(1000).extract_model()
        assert isinstance(m, _DiscreteParametricModel)

    def test_binomial(self):
        set_seed(0)
        d = Distribution("BINOMIAL", 0, 10, 0.5)
        assert list(d.simulate(1000))
        assert d.get_sup_bound == 10
        assert d.get_inf_bound == 0
        assert d.get_probability == 0.5
        assert d.get_parameter == -1
        assert d.get_ident() == 1

        d = Binomial(0, 10, 0.5)
        assert list(d.simulate(1000))

        m = d.simulate(1000).extract_model()
        assert isinstance(m, _DiscreteParametricModel)

    def test_poisson(self):
        set_seed(0)
        d = Distribution("POISSON", 0, 2)
        assert list(d.simulate(1000))
        assert d.get_sup_bound == -1
        assert d.get_inf_bound == 0
        assert d.get_probability == -1
        assert d.get_parameter == 2
        assert d.get_ident() == 2

        d = Poisson(0, 2)
        assert list(d.simulate(1000))

        m = d.simulate(1000).extract_model()
        assert isinstance(m, _DiscreteParametricModel)

    def test_neg_binomial(self):
        set_seed(0)
        d = Distribution("NEGATIVE_BINOMIAL", 0, 1, 0.5)
        assert list(d.simulate(1000))
        assert d.get_sup_bound == -1
        assert d.get_inf_bound == 0
        assert d.get_probability == 0.5
        assert d.get_parameter == 1
        assert d.get_ident() == 3
        d = NegativeBinomial(0, 1, 0.5)
        assert list(d.simulate(1000))

        m = d.simulate(1000).extract_model()
        assert isinstance(m, _DiscreteParametricModel)

    def test_gaussian_display(self):
        """Display a Gaussian distribution"""
        d1 = ContinuousDistribution("GAUSSIAN", -3, 10)
        assert(d1.display()[1:9]) == "GAUSSIAN"

    def test_gaussian(self):
        set_seed(0)
        d1 = ContinuousDistribution("GAUSSIAN", -3, 10)
        val = d1.simulate(1000)        
        # hist, sim = val[0], val[1]
        # hist = ContinuousHistogram(val)
        # assert sim
        # assert hist
        assert val
        assert isinstance(d1, _ContinuousParametricModel)
        d2 = Gaussian(-3, 10)
        assert d2

    def test_multinomial(self):
        """Test multinomial (i.e. categorical) distribution"""
        set_seed(0)
        p = [0.1, 0.6, 0.3]
        d = Multinomial(p)
        for i in range(len(p)):
            assert p[i] == d.mass(i)
        assert(Histogram([d.simulation() for i in range(100)]))
        try:
            d = Multinomial([0.1, 0.6, 0.29])
        except:
            assert True
        else:
            assert False, "Bad sum for probabilties"
        try:
            d = Multinomial([0.1, 0.6, 0.31])
        except:
            assert True
        else:
            assert False, "Bad sum for probabilties"
        try:
            d = Multinomial([])
        except:
            assert True
        else:
            assert False, "Bad sum for probabilties"
        try:
            d = Multinomial([0.1, 0.6, "a"])
        except:
            assert True
        else:
            assert False, "Bad type for probabilties"
        try:
            d = Multinomial([-0.1, 0.6, 0.4, 0.1])
        except:
            assert True
        else:
            assert False, "Bad value for probabilties"
        try:
            d = Multinomial([1.1])
        except:
            assert True
        else:
            assert False, "Bad value for probabilties"

    def test_mass(self):
        """test mass function"""
        dist = Binomial(1,15,0.2)
        assert dist.mass(0) == 0
        assert dist.mass(16) == 0
        for i in range(1,16):
            assert dist.mass(i)

    def test_simulation(self):
        set_seed(0)
        """simulate a vector of realizations"""
        d = Uniform(0, 1)
        try:
            import numpy

            l = numpy.zeros(100000)
            for i in range(len(l)):
                l[i] = d.simulation()
            assert (0 < sum(l)) & (sum(l) < len(l))
        except:
            pass

    def test_getters(self):
        dist = Distribution(Histogram([1, 1, 1, 2, 2, 2, 3, 3, 3]))
        assert dist.get_mean == 2
        assert 0.3333 < dist.get_max < 0.3334
        assert dist.get_mean == 2
        assert 0.6666 < dist.get_variance < 0.6667

    def test_set_seed(self):
        """ "Setting simulation seed"""

        d = Distribution("POISSON", 0, 2.5)
        set_seed(0)
        # Simulate and get histograms
        s1 = str(list(d.simulate(200)))
        s2 = str(list(d.simulate(200)))
        assert s1 != s2
        set_seed(0)
        s3 = str(list(d.simulate(200)))
        assert s1 == s3
        #return s1, s2, s3

class TestContinuousModel:
    """Test the _ContinuousParametricModel class (data-less model)"""

    def test_constructor_from_ident(self):
        m = _ContinuousParametricModel(2, -3., 10., 0., enums.angle_unit["RADIAN"])
        assert m
        assert isinstance(m, _ContinuousParametric)

    def test_constructor_from_file(self, myicontinuous):
        m = myicontinuous.constructor_from_file()
        assert m
        lines = [l for l in str(m).splitlines() if l.strip()]
        assert lines[0] == "GAUSSIAN   MEAN : -3   STANDARD_DEVIATION : 3"
        assert "variance: 9" in lines[-1]

    def test_Gamma(self):
        from openalea.stat_tool.distribution import Gamma
        d = Gamma(0.2, 1.3)
        assert d
        assert d.get_plotable()

    def test_Gaussian(self):
        from openalea.stat_tool.distribution import Gaussian
        d = Gaussian(-3, 10)
        assert d
        assert d.get_plotable()

    def test_InverseGaussian(self):
        from openalea.stat_tool.distribution import InverseGaussian
        d = InverseGaussian(1, 10)
        assert d
        assert d.get_plotable()

    def test_VonMises(self):
        from openalea.stat_tool.distribution import VonMises
        d = VonMises(-3,10)
        assert d
        assert d.get_plotable()

    def test_ZeroInflatedGamma(self):
        from openalea.stat_tool.distribution import ZeroInflatedGamma
        d = ZeroInflatedGamma(0.2, 1.3, 0.2)
        assert d
        assert d.get_plotable()

    def test_str(self):
        m = _ContinuousParametricModel(2, -3., 10., 0., enums.angle_unit["RADIAN"])
        s = str(m)
        assert "GAUSSIAN" in s
        assert "MEAN : -3" in s
        assert "STANDARD_DEVIATION : 10" in s

    def test_get_plotable(self):
        from openalea.stat_tool.distribution import VonMises
        m = VonMises(-3,10)
        p = m.get_plotable()
        assert p
        assert len(p) == 1

    def test_save_roundtrip(self):
        m = _ContinuousParametricModel(2, -3., 10., 0., enums.angle_unit["RADIAN"])
        m.save("test_cont.dat")
        m2 = _ContinuousParametricModel("test_cont.dat")
        assert str(m) == str(m2)
        import os

        os.remove("test_cont.dat")

class TestContinuousDistributionData:
    """Test the _ContinuousDistributionData class"""

    def test_constructor_from_values(self):
        d = _ContinuousParametric(2, -3., 10., 0., enums.angle_unit["RADIAN"])
        n = 100
        val = []
        for i in range(n):
            val.append(d.simulate())
        h = _ContinuousDistributionData(val)
        assert h

    def test_str(self):
        d = _ContinuousParametric(2, -3., 10., 0., enums.angle_unit["RADIAN"])
        n = 100
        val = []
        for i in range(n):
            val.append(d.simulate())
        h = _ContinuousDistributionData(val)
        s = str(h)
        assert s

    def test_get_plotable(self):
        d = _ContinuousParametric(2, -3., 10., 0., enums.angle_unit["RADIAN"])
        n = 100
        val = []
        for i in range(n):
            val.append(d.simulate())
        h = _ContinuousDistributionData(val) 
        p = h.get_plotable()
        assert p
        assert len(p) == 1

    def test_estimate_zero_inflated_gamma(self):
        data = [0, 0, 1.2, 2.5, 2.7, 4.8, 5.1]
        d = Estimate(data, "ZERO_INFLATED_GAMMA")
        assert d
        

if __name__ == "__main__":
    
    m = _ContinuousParametricModel(2, -3., 10., 0., enums.angle_unit["RADIAN"])
    myicontinuous = interface(m, "data/continuous1.dist", _ContinuousParametricModel)
    
    T = TestDistribution()    
    T.test_neg_binomial()
    # T.test_gaussian()
    T.test_gaussian_display()        
    C = TestContinuousModel()    
    C.test_constructor_from_ident()
    C.test_constructor_from_file(myicontinuous)
    C.test_get_plotable()
    C.test_Gamma()
    C.test_Gaussian()
    C.test_InverseGaussian()
    C.test_VonMises()
    C.test_ZeroInflatedGamma()    
    H = TestContinuousDistributionData()
    H.test_constructor_from_values()
    H.test_get_plotable()
    H.test_str()
    H.test_estimate_zero_inflated_gamma()
