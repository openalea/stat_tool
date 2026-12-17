/*------------------------------------------------------------------------------
 *
 *        VPlants.Stat_Tool : VPlants Statistics module
 *
 *        Copyright 2006-2007 INRIA - CIRAD - INRA
 *
 *        File author(s): Yann Guédon <yann.guedon@cirad.fr>
 *                        Jean-Baptiste Durand <Jean-Baptiste.Durand@imag.fr>
 *                        Samuel Dufour-Kowalski <samuel.dufour@sophia.inria.fr>
 *                        Christophe Pradal <christophe.prada@cirad.fr>
 *                        Thomas Cokelaer <Thomas.Cokelaer@inria.fr>
 *
 *        Distributed under the GPL 2.0 License.
 *        See accompanying file LICENSE.txt or copy at
 *           http://www.gnu.org/licenses/gpl-2.0.txt
 *
 *        OpenAlea WebSite : http://openalea.gforge.inria.fr
 *
 *        $Id$
 *
 *-----------------------------------------------------------------------------*/



#include "wrapper_util.h"
#include "export_distribution.h"

#include "stat_tool/distribution.h"
#include "stat_tool/stat_label.h"
#include "stat_tool/vectors.h"

#include <boost/python.hpp>
// definition of boost::python::len
#include <boost/python/detail/api_placeholder.hpp>
// definition of boost::python::make_constructor
#include <boost/python/make_constructor.hpp>
#include <boost/shared_ptr.hpp>

using namespace boost::python;
using namespace boost;
using namespace stat_tool;


#include "boost_python_aliases.h"

////////////////////// Export DiscreteParametricModel ////////////////////////////////



class DistributionWrap {

public:

  static boost::shared_ptr<Distribution> distribution_from_mass(const boost::python::list& mass)
  {
    StatError error;
    Distribution *d = NULL;
    int nb_values = boost::python::len(mass);
    double cumul = 0.;
    bool status = true;
    double *probs = NULL;
    
    probs = new double[nb_values];

    for (int i = 0; i < nb_values; i++) {
      extract<double> x(mass[i]); 
      if (x.check()) {
        probs[i] = x();
        if ((probs[i] < 0) || (probs[i] > 1)) { 
          status = false;
          error.update(STAT_error[STATR_VALUE]);
          ostringstream correction_message;
          correction_message << " should be between 0 and 1.";
          error.correction_update(STAT_word[STATW_PROBABILITY],
                                    (correction_message.str()).c_str(),
                                    1, i+1);} 
        else 
          cumul += probs[i];}
      else {
         status = false;
         error.update(STAT_error[STATR_VARIABLE_TYPE]);}}
    if ((status) && ((cumul < CUMUL_THRESHOLD) || (cumul > 1.))) {
        status = false;
        error.update(STAT_parsing[STATP_PROBABILITY_SUM]);
    }
                        
    if (!status) {
    	stat_tool::wrap_util::throw_error(error);
    	return NULL;
    } else {
    	d = new Distribution(nb_values, probs);
      delete [] probs;
      return boost::shared_ptr<Distribution>(d); 
    }
  }

  static MultiPlotSet*
  get_plotable_dists(const Distribution &p,
      const boost::python::list& dist_list)
  {
    StatError error;
    int nb_dist = boost::python::len(dist_list);
    stat_tool::wrap_util::auto_ptr_array<const Distribution *> dists(
        new const Distribution*[nb_dist]);

    for (int i = 0; i < nb_dist; i++)
      dists[i] = extract<const Distribution*> (dist_list[i]);

    const Distribution** d = dists.get();

    MultiPlotSet *ret = p.get_plotable_distributions(error, nb_dist, d);
    if (!ret)
      stat_tool::wrap_util::throw_error(error);
//    for (int i = 0; i < nb_dist; i++)
 //       delete dists[i];

    return ret;
  }

  static MultiPlotSet*
  survival_get_plotable(const Distribution &p)
  {
    StatError error;
    MultiPlotSet *ret = p.survival_get_plotable(error);
    if (!ret)
      ERROR;
    return ret;
  }

  static double
  mass(const Distribution &p, int v)
  {    
    if (v < p.offset | v >= p.nb_value)
      return 0;
    else 
      return p.mass[v];
  }

  static MultiPlotSet*
  get_plotable(const Distribution &p)
  {
    MultiPlotSet *ret = p.get_plotable();
    return ret;
  }

    // survival_ascii_write wrapping
    WRAP_METHOD_SURVIVAL_ASCII_WRITE( Distribution);

    //survival_spreadsheet_write wrapping
    WRAP_METHOD_SURVIVAL_SPREADSHEET_WRITE( Distribution);

    // survival_plot_write wrapping
    WRAP_METHOD_SURVIVAL_PLOT_WRITE( Distribution);

    //truncate
    WRAP_METHOD1(Distribution, truncate, DiscreteParametricModel, int);

};




// Boost.Python Wrapper export function
void class_distribution()
{

#define WRAP DistributionWrap
  // Distribution base class
  class_< Distribution>("_Distribution")
    .def(init< boost::python::optional< int > > ())
    .def(init<const FrequencyDistribution&>())
    .def(init<const Distribution&, double>())
    .def(init<const Distribution&, boost::python::optional< distribution_transformation, int > >())
    .def("__init__", make_constructor(DistributionWrap::distribution_from_mass))

    .def(self_ns::str(self)) // __str__
    .def( self == self )
    .def( self != self )


    // todo siwth cto properties ?
    .add_property("nb_value", &Distribution::nb_value,
        "Number of values above zero")
    .def_readonly("get_alloc_nb_value", &Distribution::alloc_nb_value,
        "Number of values with zero probability")
    .def_readonly("get_max", &Distribution::max,
        "probability maximum")
    .def_readonly("get_complement", &Distribution::complement,
        "complementary probability")
    .def_readonly("get_mean", &Distribution::mean,
        "mean")
    .def_readonly("get_variance", &Distribution::variance,
        "variance")
    .def_readonly("get_nb_parameter", &Distribution::nb_parameter,
        "number of unknown parameters")

    .def("mass", WRAP::mass, "return probability of a given value")
    .def("simulation", &Distribution::simulation, "simulate one realization")

    // no tested. is it useful ?
    DEF_RETURN_VALUE_NO_ARGS("get_plotable_list", WRAP::get_plotable_dists,
        "Return a plotable for a list of distribution")
    DEF_RETURN_VALUE_NO_ARGS("survival_get_plotable", WRAP::survival_get_plotable,
        "Return a survival plotable")
    DEF_RETURN_VALUE_NO_ARGS("get_plotable", WRAP::get_plotable,
        "Return a plotable")

    .def("survival_ascii_write", WRAP::survival_ascii_write,
        "Return a string containing the object description (survival viewpoint)")
    .def("survival_plot_write", WRAP::survival_plot_write,
        args("prefix", "title"), "Write GNUPLOT files (survival viewpoint)")
    .def("survival_spreadsheet_write", WRAP::survival_spreadsheet_write,
        args("filename"),"Write object to filename (spreadsheet format)")
    DEF_RETURN_VALUE("truncate", WRAP::truncate,
        args("index"),  "See Truncate")


    /*
     *
   NOT DONE but may be considered::

   double *mass;           // probabilites de chaque valeur
   double *cumul;          // fonction de repartition

   void max_computation();
   void mean_computation();
   void variance_computation();

   std::ostream& ascii_characteristic_print(...
   std::ostream& spreadsheet_characteristic_print(...
   std::ostream& spreadsheet_print(...
   std::ostream& spreadsheet_print(

   int plot_nb_value_computation(const FrequencyDistribution *histo = 0) const;

   bool plot_print(const char *path , double *concentration , double scale) const;
   bool plot_print(const char *path , const FrequencyDistribution *histo = 0) const;

   virtual std::ostream& plot_title_print(std::ostream &os) const { return os; }
   bool survival_plot_print(const char *path , double *survivor) const;
   std::ostream& print(std::ostream&) const;

   void plotable_mass_write(SinglePlot &plot , double scale = 1.) const;
   void plotable_cumul_write(SinglePlot &plot) const;
   void plotable_cumul_matching_write(SinglePlot &plot , const Distribution &reference_dist) const;
   void plotable_concentration_write(SinglePlot &plot) const;
   void plotable_survivor_write(SinglePlot &plot) const;

   void convolution(Distribution &dist1 , Distribution &dist2 ,  int inb_value = I_DEFAULT);

   void nb_value_computation();
   void offset_computation();
   double concentration_computation() const;

   void cumul_computation();
   double* survivor_function_computation() const;
   double* concentration_function_computation() const;
   void log_computation();

   double survivor_likelihood_computation(const FrequencyDistribution &histo) const;
   double chi2_value_computation(const FrequencyDistribution &histo) const;
   void chi2_degree_of_freedom(const FrequencyDistribution &histo , Test &test) const;

   void penalty_computation(double weight , int type , double *penalty , int outside) const;


   bool plot_write(StatError &error , const char *prefix , int nb_dist ,
                   const Distribution **idist , const char *title) const;



   double mean_absolute_deviation_computation() const;
   double skewness_computation() const;
   double kurtosis_computation() const;
   double information_computation() const;

   double first_difference_norm_computation() const;
   double second_difference_norm_computation() const;

   double likelihood_computation(const Reestimation<double> &histo) const   { return histo.likelihood_computation(*this); }
   void chi2_fit(const FrequencyDistribution &histo , Test &test) const;


   DiscreteParametricModel* truncate(StatError &error , int imax_value) const;
*/


    ;
#undef WRAP

}




class DiscreteParametricWrap
{

public:

    static int get_ident(const DiscreteParametric& Model)
    { return int(Model.ident); }

};

void class_discrete_parametric()
{

#define WRAP DiscreteParametricWrap

  // DiscreteParametric base class
  class_< DiscreteParametric, bases< Distribution > >
    ("_DiscreteParametric", init< int, discrete_parametric, boost::python::optional< int, int, double, double > >())
    .def(init<discrete_parametric, int, int, double, double, boost::python::optional< double > >())
    .def(init<int, int>())
    .def(init<const Distribution&, boost::python::optional<int> >())
    .def(init<const Distribution&, double>())
    .def(init<const DiscreteParametric&, double>())
    .def(init<const FrequencyDistribution& >())
    .def(init<const DiscreteParametric&, boost::python::optional< distribution_transformation, int> >())
    .def(init<Distribution&>())
    .def(init<DiscreteParametric&>())
    //to remove
    .def(init<Distribution&>())
    .def("get_ident", DiscreteParametricWrap::get_ident)
    .def_readonly("get_inf_bound", &DiscreteParametric::inf_bound)
    .def_readonly("get_sup_bound", &DiscreteParametric::sup_bound)
    .def_readonly("get_parameter", &DiscreteParametric::parameter)
    .def_readonly("get_probability", &DiscreteParametric::probability)
    .def(self_ns::str(self))
    .def("simulate", &DiscreteParametric::simulation, "Simulation of one value")

    ;

  /*
   *
   NOT DONE but may be considered later

    std::ostream& ascii_print(std::ostream &os) const;
    std::ostream& spreadsheet_print(std::ostream &os) const;
    std::ostream& plot_title_print(std::ostream &os) const;

    void nb_parameter_update();

    void binomial_computation(int inb_value , char mode);
    void poisson_computation(int inb_value , double cumul_threshold , char mode);
    void negative_binomial_computation(int inb_value , double cumul_threshold , char mode);
    void uniform_computation();

    double renewal_likelihood_computation(...
    void expectation_step(...
    void reestimation(const Reestimation<double> *reestim , int nb_estim = 1);

    double state_occupancy_likelihood_computation(...
    double state_occupancy_likelihood_computation(...
    void expectation_step(...
    void expectation_step(...
    int nb_parameter_computation();

    double parametric_mean_computation() const;
    double parametric_variance_computation() const;
    double parametric_skewness_computation() const;
    double parametric_kurtosis_computation() const;

    void computation(int min_nb_value = 1 , double cumul_threshold = CUMUL_THRESHOLD);
  */

#undef WRAP

}





// Wrapper class

class DiscreteParametricModelWrap
{

public:

  static boost::shared_ptr<DiscreteParametricModel> parametric_model_from_file(char* filename)
  {
    StatError error;
    DiscreteParametricModel *model = NULL;
    model = DiscreteParametricModel::ascii_read(error, filename);

    if(model == NULL) {
    	stat_tool::wrap_util::throw_error(error);
    	return NULL;
    } else
    	return boost::shared_ptr<DiscreteParametricModel>(model);
  }

  static boost::shared_ptr<DiscreteParametricModel> parametric_model_from_ident(int iident = I_DEFAULT ,
          int iinf_bound = I_DEFAULT , int isup_bound = I_DEFAULT ,
          double iparameter = D_DEFAULT, double iprobability = D_DEFAULT, double cumul_threshold = CUMUL_THRESHOLD)
  {
    DiscreteParametricModel *model = NULL;
    discrete_parametric ident = CATEGORICAL;

    if (iident != I_DEFAULT)
       ident = discrete_parametric(iident);

    model = new DiscreteParametricModel(ident, iinf_bound, isup_bound,
                                        iparameter, iprobability, cumul_threshold);

    if(model == NULL) {
    	// In principle the constructor above cannot fail, even if parameters are not admissible.
    	// In this case, simulation / plot / etc. will fail.
		// stat_tool::wrap_util::throw_error(error);
		return NULL;
	} else
		return boost::shared_ptr<DiscreteParametricModel>(model);
  }

  static boost::shared_ptr<DiscreteParametricModel> parametric_model_from_ident2(int iident = I_DEFAULT ,
          int iinf_bound = I_DEFAULT , int isup_bound = I_DEFAULT ,
          double iparameter = D_DEFAULT, double iprobability = D_DEFAULT)
  {

    return parametric_model_from_ident(iident, iinf_bound, isup_bound,
                                         iparameter, iprobability);

  }


  // simulation method wrapping
  WRAP_METHOD1(DiscreteParametricModel, simulation, DiscreteDistributionData, int);

  // extract_data method wrapping
  WRAP_METHOD0(DiscreteParametricModel, extract_data, DiscreteDistributionData);

  // survival_ascii_write wrapping
  WRAP_METHOD_SURVIVAL_ASCII_WRITE(DiscreteParametricModel);

  //survival_spreadsheet_write wrapping
  WRAP_METHOD_SURVIVAL_SPREADSHEET_WRITE(DiscreteParametricModel);

  // survival_plot_write wrapping
  WRAP_METHOD_SURVIVAL_PLOT_WRITE(DiscreteParametricModel);

//   static void plot_write(const DiscreteParametricModel& p,
// 			 const std::string& prefix, const std::string& title,
// 			 const boost::python::list& dist_list)
//   {
//     StatError error;

//     int nb_dist = boost::python::len(dist_list);
//     stat_tool::wrap_util::auto_ptr_array<const Distribution *>
//       dists(new const Distribution*[nb_dist]);

//     const Distribution &d = (const Distribution&)(p);

//     if(!d.plot_write(error, prefix.c_str(), nb_dist, dists.get(), title.c_str()))
//       stat_tool::wrap_util::throw_error(error);
//   }


  static MultiPlotSet* get_plotable(const DiscreteParametricModel& p,
				const boost::python::list& dist_list)
  {

    cout << "get_plotable" << endl;
    StatError error;
    int nb_dist = boost::python::len(dist_list);
    stat_tool::wrap_util::auto_ptr_array<const Distribution *>
      dists(new const Distribution*[nb_dist]);

    for (int i = 0; i < nb_dist; i++)
      dists[i] = extract<const Distribution*>(dist_list[i]);

    const Distribution** d = dists.get();

    MultiPlotSet* ret = p.get_plotable_distributions(error, nb_dist, d);
    if(!ret)
      stat_tool::wrap_util::throw_error(error);

    //for (int i = 0; i < nb_dist; i++)
    //    delete dists[i];

    return ret;
  }

  //survival_get_plotable wrapping
  WRAP_METHOD_SURVIVAL_GET_PLOTABLE(DiscreteParametricModel);

  //file_ascii_write wrapping
  WRAP_METHOD_FILE_ASCII_WRITE(DiscreteParametricModel);

  // likelihood computation with p->frequency_distribution
  static double likelihood_computation(const DiscreteParametricModel& p)
  {
	  StatError error;
	  FrequencyDistribution *data = NULL;
	  double l = D_INF;

	  data = p.extract_data(error);
	  if (data == NULL) {
		  error.update(STAT_error[STATR_NO_DATA]);
		  stat_tool::wrap_util::throw_error(error);
	  } else {
	  	  l = p.likelihood_computation(*data);
	  }
	  return l;
  }

  // likelihood computation with given data
  static double likelihood_computation_histo(const DiscreteParametricModel& p, const FrequencyDistribution &histo)
  {
  	  return p.likelihood_computation(histo);
  }


};




void class_discrete_parametric_model()
{

#define WRAP DiscreteParametricModelWrap


  // DiscreteParametricModel
  class_< DiscreteParametricModel, bases< DiscreteParametric, StatInterface > >
  ("_DiscreteParametricModel", "Parametric model", init <const FrequencyDistribution& >())

  .def(init< discrete_parametric, int, int, double, double, boost::python::optional< double > >())
  // this constructor clashes with the previous one and fail to pass tests.
  //.def(init< int, boost::python::optional <discrete_parametric, int, int, double, double > >())
  .def(init <const Distribution& >())
  .def(init <const DiscreteParametric& >())
  .def(init <const DiscreteParametric&, const FrequencyDistribution* >())
  .def(init <const DiscreteParametricModel& , boost::python::optional< bool> >())

  .def("__init__", make_constructor(DiscreteParametricModelWrap::parametric_model_from_file))
  .def("__init__", make_constructor(DiscreteParametricModelWrap::parametric_model_from_ident))
  .def("__init__", make_constructor(DiscreteParametricModelWrap::parametric_model_from_ident2))
  .def(self_ns::str(self)) // __str__

  /*.def("get_histogram", &DiscreteParametricModel::get_histogram,
    	return_value_policy< manage_new_object >(),
    	"returns histogram")
*/
    // Output
  .def("get_plotable", DiscreteParametricModelWrap::get_plotable,
    		return_value_policy< manage_new_object >(),
    		"Return a plotable for a list of distribution")
  .def("get_plotable", &StatInterface::get_plotable,
    		return_value_policy< manage_new_object >(),
    		"Return a plotable (no parameters)")
	.def("likelihood", DiscreteParametricModelWrap::likelihood_computation,
			"Return loglikelihood value")
	.def("likelihood", DiscreteParametricModelWrap::likelihood_computation_histo,
			"Return loglikelihood value")

//     .def("plot_write", DiscreteParametricModelWrap::plot_write,
// 	 args("prefix", "title", "dists"),
// 	 "Write GNUPLOT files (with prefix) for a list of distribution")

//     .def("plot_write", &StatInterfaceWrap::plot_write,
// 	 args("prefix", "title"),
// 	  "Write GNUPLOT files (with prefix)")

    .def("survival_ascii_write", WRAP::survival_ascii_write,
    		"Return a string containing the object description (survival viewpoint)")
    .def("survival_plot_write", WRAP::survival_plot_write,
    		args("prefix", "title"),
    		"Write GNUPLOT files (survival viewpoint)")
    .def("survival_get_plotable", WRAP::survival_get_plotable,
    		return_value_policy< manage_new_object >(),
    		"Return a plotable object")
    .def("survival_spreadsheet_write", WRAP::survival_spreadsheet_write,
    		args("filename"),
    		"Write object to filename (spreadsheet format)")
    .def("extract_data", WRAP::extract_data,
    		return_value_policy< manage_new_object >(),
    		"Return the 'data' part of the model")
    .def("simulate", WRAP::simulation,
    		return_value_policy< manage_new_object >(),
    		args("nb_value"),
    		"Simulate values")
    .def("simulate", &DiscreteParametric::simulation,
    		"Simulate one value")
    .def("file_ascii_write", WRAP::file_ascii_write,
    		"Return a string containing the object description")
    ;

  //remains to be done if needed
  /*
    DiscreteParametricModel(const Distribution &dist , const FrequencyDistribution *histo);
    DiscreteParametricModel(const DiscreteParametric &dist , const FrequencyDistribution *histo);

    std::ostream& line_write(std::ostream &os) const;
    std::ostream& ascii_write(std::ostream &os , bool exhaustive = false) const;
    bool spreadsheet_write(StatError &error , const char *path) const;
    bool plot_write(StatError &error , const char *prefix ,const char *title = 0) const;

*/
#undef WRAP
}



class ContinuousParametricWrap
{

public:

    static int get_ident(const ContinuousParametric& Model)
    { return int(Model.ident); }

    static boost::shared_ptr<ContinuousParametric> parametric_model_from_ident(int iident, 
      double ilocation = D_INF, double idispersion = D_DEFAULT, double izero_probability = D_DEFAULT, 
      int iunit = int(DEGREE))
    {
      continuous_parametric ident = continuous_parametric(iident);
      angle_unit unit = angle_unit(iunit);
      ContinuousParametric *dist = NULL;

      dist = new ContinuousParametric(ident, ilocation, idispersion, izero_probability, unit);
      return boost::shared_ptr<ContinuousParametric>(dist);
    }

    static double simulation1(const ContinuousParametric& dist)
    {
      return dist.simulation();
    }

    static boost::python::list simulation(const ContinuousParametric& dist, int sample_size)
    {
      int i;
      double val;
      StatError error;
      boost::python::list ret;
      std::vector<double> sim;

      sim = dist.simulation(error, sample_size);
      if (sim.size() == sample_size) {
        for (i=0; i < sample_size; i++) {
          val = sim[i];
          ret.append(val);
        }
      } else {
        stat_tool::wrap_util::throw_error(error);
      }
      return ret;
    }
};
 
void class_continuous_parametric()
{

#define WRAP ContinuousParametricWrap

  // ContinuousParametric base class
  class_< ContinuousParametric >("_ContinuousParametric" )
    .def(init< const ContinuousParametric&>())
    .def("__init__", make_constructor(ContinuousParametricWrap::parametric_model_from_ident))
    // .def("ascii_parameter_print", &ContinuousParametric::ascii_parameter_print, "Print parameters")
    .def("get_ident", ContinuousParametricWrap::get_ident)
    .def("get_plotable", &StatInterface::get_plotable,
    		return_value_policy< manage_new_object >(),
    		"Return a plotable (no parameters)")    
    // .def(self_ns::str(self))
    .def("simulate", WRAP::simulation1, "Simulation of one value")
    .def("simulate", WRAP::simulation,
    		args("nb_value"),
    		"Simulate values")    
    ;

  
#undef WRAP

}

class ContinuousParametricModelWrap
{

public:

  static boost::shared_ptr<ContinuousParametricModel> parametric_model_from_file(char* filename)
  {
    StatError error;
    ContinuousParametricModel *model = NULL;
    model = ContinuousParametricModel::ascii_read(error, filename);

    if(model == NULL) {
    	stat_tool::wrap_util::throw_error(error);
    	return NULL;
    } else
    	return boost::shared_ptr<ContinuousParametricModel>(model);
  }

  static boost::shared_ptr<ContinuousParametricModel> parametric_model_from_ident(int iident = I_DEFAULT ,
          double ilocation = D_INF , double idispersion = D_DEFAULT , double izero_probability = D_DEFAULT,
          int iunit = D_DEFAULT)
  {
    ContinuousParametricModel *model = NULL;
    continuous_parametric ident = GAUSSIAN;
    angle_unit unit;

    if (iunit = D_DEFAULT)
      unit = RADIAN;
    else
      unit = angle_unit(iunit);

    if (iident != I_DEFAULT)
       ident = continuous_parametric(iident);

    ContinuousParametric dist(ident, ilocation, idispersion, izero_probability, unit);
    model = new ContinuousParametricModel(dist, false);

    if(model == NULL) {
      return NULL;
    } else
		return boost::shared_ptr<ContinuousParametricModel>(model);
  }

  WRAP_METHOD0(ContinuousParametricModel, extract_data, ContinuousDistributionData);

  //file_ascii_write wrapping
  WRAP_METHOD_FILE_ASCII_WRITE(ContinuousParametricModel);

/*  static boost::python::list simulation(const ContinuousParametricModel& dist, int sample_size)

    {
      int i;
      double val;
      StatError error;
      boost::python::list sim_list, res;
      std::vector<double> *sim_vec = NULL;
      ContinuousDistributionData *histo = NULL;
      std::pair<ContinuousDistributionData, std::vector<double> > sim;

      sim = dist.simulation(error, sample_size);
      histo = new ContinuousDistributionData(sim.first);
      sim_vec = &sim.second;
      res.append(boost::shared_ptr<ContinuousDistributionData>(histo));
      if (sim_vec->size() == sample_size) {
        for (i=0; i < sample_size; i++) {
          val = (*sim_vec)[i];
          sim_list.append(val);
        }
      } else {
        stat_tool::wrap_util::throw_error(error);
      }

      res.append(sim_list);
      return res;
    }
*/
static boost::shared_ptr<ContinuousDistributionData> simulation(const ContinuousParametricModel& dist, int sample_size)

    {
      int i;
      double val;
      StatError error;
      std::pair<ContinuousDistributionData, std::vector<double> > sim;
      ContinuousDistributionData *histo = NULL;

      sim = dist.simulation(error, sample_size);
      histo = new ContinuousDistributionData(sim.first);
      return boost::shared_ptr<ContinuousDistributionData>(histo);
    }

static boost::shared_ptr<ContinuousParametricModel>  continous_parametric_estimation(const boost::python::list data, 
                                                                                    int iident)
  {
    StatError error;
    continuous_parametric ident = continuous_parametric(iident);    
    ContinuousParametricModel *model = NULL;
    ContinuousParametric *dist = NULL;
    const int n = boost::python::len(data);
    int i;
    bool status = true;
    std::vector<double> data_v;
    ContinuousDistributionData *histo = NULL;
    std::vector<int> *iidentifier = NULL;
    const std::vector<std::vector<int> > int_vector(0);
    std::vector<std::vector<double> > *real_vector = NULL;
    Vectors *vec = NULL;

    error.init();

    if (n > 0) 
      data_v.resize(n);
    else {
      status = false;
      error.update(STAT_error[STATR_NO_DATA]);
    }
    
    if (status) {
      for (i = 0; i < n; i++) {
        extract<double> x(data[i]); 
        if (x.check()) 
            data_v[i] = x();
        else {
          status = false;
          error.update(STAT_error[STATR_VARIABLE_TYPE]);
          ostringstream correction_message;
          correction_message << " expecting a float or int ";
          error.correction_update(" at position i: ",
                                    (correction_message.str()).c_str(),
                                    1, i+1);} 
      }
    }    
    if (!status)
       stat_tool::wrap_util::throw_error(error);
    else {
      real_vector = new std::vector<std::vector<double> >(n);
      iidentifier = new std::vector<int>(n);

       for (i = 0; i < n; i++) {
          (*real_vector)[i].push_back(data_v[i]);
          (*iidentifier)[i] = i;
       }
        
      vec = new Vectors(n, *iidentifier, 0, 1, int_vector, *real_vector);
      dist = new ContinuousParametric(ident);

      switch (ident) {
        case GAMMA :
          vec-> gamma_estimation(0, dist);
          break;

        case GAUSSIAN :
          vec->gaussian_estimation(0, dist);
          break;

        case INVERSE_GAUSSIAN :
          vec->inverse_gaussian_estimation(0,  dist);
          break;

        case VON_MISES :
          vec->von_mises_estimation(0, dist);
          break;

        case ZERO_INFLATED_GAMMA : 
          vec->zero_inflated_gamma_estimation(0, dist);
          break;

        default:
          delete dist;
          error.update(STAT_error[STATR_VALUE]);
          ostringstream correction_message;
          correction_message << " bad continuous distribution type ";
          error.correction_update(" : ",
                                    (correction_message.str()).c_str(),
                                    1, ident);}           
      if (dist != NULL) {
        histo = new ContinuousDistributionData(data_v);
        model = new ContinuousParametricModel(*dist, histo);
        delete histo;        
        delete iidentifier;
        delete real_vector;
        delete vec;
      }

    }
    return boost::shared_ptr<ContinuousParametricModel> (model);
  }
    
    
    

};

void class_continuous_parametric_model()
{

#define WRAP ContinuousParametricModelWrap

  // ContinuousParametricModel
  class_< ContinuousParametricModel, bases< ContinuousParametric, StatInterface > >
  ("_ContinuousParametricModel", "Parametric model", init<const ContinuousParametric &>())

  .def(init <const ContinuousParametricModel& >())
  .def("__init__", make_constructor(ContinuousParametricModelWrap::parametric_model_from_file))
  .def("__init__", make_constructor(ContinuousParametricModelWrap::parametric_model_from_ident))
  .def(self_ns::str(self)) // __str__

    // Output
  .def("get_plotable", &StatInterface::get_plotable,
    		return_value_policy< manage_new_object >(),
    		"Return a plotable (no parameters)")
  .def("extract_data", WRAP::extract_data,
    		return_value_policy< manage_new_object >(),
    		"Return the 'data' part of the model")        
  .def("file_ascii_write", WRAP::file_ascii_write,
    		"Return a string containing the object description")
  .def("simulate", WRAP::simulation,
    		args("nb_value"),
    		"Simulate values and get histogram")

    ;

  def("continuous_parametric_estimation", WRAP::continous_parametric_estimation, "Parametric model estimation") ;

#undef WRAP

}

void class_histogram()
{

  // ContinuousDistributionData
  class_< Histogram >
  ("_Histogram", "Histogram", init<const Histogram &>())

  .def(init <const Histogram& >())    
  ;
}



class ContinuousDistributionDataWrap
{

public:

  static boost::shared_ptr<ContinuousDistributionData> continuous_distribution_data_from_list(boost::python::list values) 
  {
    StatError error;
    Histogram *hist = NULL;
    std::vector<double> data;
    ContinuousDistributionData* res = NULL;
    bool status = true;
    const int n = boost::python::len(values);
    int i;

    error.init();

    if (n > 0) 
      data.resize(n);
    else {
      status = false;
      error.update(STAT_error[STATR_NO_DATA]);
    }
    
    if (status) {
      for (i = 0; i < n; i++) {
        extract<double> x(values[i]); 
        if (x.check()) 
            data[i] = x();
        else {
          status = false;
          error.update(STAT_error[STATR_VARIABLE_TYPE]);
          ostringstream correction_message;
          correction_message << " expecting a float or int ";
          error.correction_update(" at position i: ",
                                    (correction_message.str()).c_str(),
                                    1, i+1);} 
      }
    }
    if (!status)
       stat_tool::wrap_util::throw_error(error);
    else {
        hist = new Histogram(data);
        res = new ContinuousDistributionData(*hist);    
    }
    return boost::shared_ptr<ContinuousDistributionData>(res);
  }
   
  WRAP_METHOD0(ContinuousDistributionData, extract_model, ContinuousParametricModel);
  
};

void class_continuous_distribution_data()
{

  #define WRAP ContinuousDistributionDataWrap

  // ContinuousDistributionData
  class_< ContinuousDistributionData, bases< Histogram, StatInterface > >
  ("_ContinuousDistributionData", "Histogram with Parametric model", init<const ContinuousDistributionData &>())

  .def("__init__", make_constructor(ContinuousDistributionDataWrap::continuous_distribution_data_from_list))

  .def(init <const ContinuousDistributionData& >())

  .def(self_ns::str(self)) // __str__

  .def("extract_model", WRAP::extract_model,
    		return_value_policy< manage_new_object >(),
    		"Return model associated with data")        

  .def("get_plotable", &StatInterface::get_plotable,
    		return_value_policy< manage_new_object >(),
    		"Return a plotable (no parameters)")
    ;

    #undef WRAP

}
 // class_< Distribution>("_Distribution")
//     .def(init< boost::python::optional< int > > ())

