/* -*-c++-*-
 *  ----------------------------------------------------------------------------
 *
 *       StructureAnalysis: Identifying patterns in plant architecture and development
 *
 *       Copyright 1995-2019 CIRAD AGAP
 *
 *       File author(s): Yann Guedon (yann.guedon@cirad.fr)
 *
 *       $Source$
 *       $Id$
 *
 *       Forum for StructureAnalysis developers:
 *
 *  ----------------------------------------------------------------------------
 *
 *                      GNU General Public Licence
 *
 *       This program is free software; you can redistribute it and/or
 *       modify it under the terms of the GNU General Public License as
 *       published by the Free Software Foundation; either version 2 of
 *       the License, or (at your option) any later version.
 *
 *       This program is distributed in the hope that it will be useful,
 *       but WITHOUT ANY WARRANTY; without even the implied warranty of
 *       MERCHANTABILITY or FITNESS For A PARTICULAR PURPOSE. See the
 *       GNU General Public License for more details.
 *
 *       You should have received a copy of the GNU General Public
 *       License along with this program; see the file COPYING. If not,
 *       write to the Free Software Foundation, Inc., 59
 *       Temple Place - Suite 330, Boston, MA 02111-1307, USA.
 *
 *  ----------------------------------------------------------------------------
 */



#ifndef DISTRIBUTION_H
#define DISTRIBUTION_H


#include "stat_tools.h"


namespace stat_tool {

  class DiscreteDistributionData;
  class ContinuousDistributionData;

  /// \brief Discrete parametric distribution with pointer on DiscreteDistributionData

  class STAT_TOOL_API DiscreteParametricModel : public StatInterface , public DiscreteParametric {

    friend class Distribution;  // Hack for Windows
    friend class FrequencyDistribution;
    friend class DiscreteDistributionData;

    friend std::ostream& operator<<(std::ostream &os , const DiscreteParametricModel &dist)
    { return dist.ascii_write(os , dist.frequency_distribution , false , false); }

  private :

    DiscreteDistributionData *frequency_distribution;  // pointer on a DiscreteDistributionData object

    std::ostream& ascii_write(std::ostream &os , const DiscreteDistributionData *histo ,
                              bool exhaustive , bool file_flag) const;
    std::ostream& spreadsheet_write(std::ostream &os , const DiscreteDistributionData *histo) const;
    bool plot_write(StatError &error , const char *prefix , const char *title ,
                    const DiscreteDistributionData *histo) const;
    MultiPlotSet* get_plotable(const DiscreteDistributionData *histo) const;

  public :

    DiscreteParametricModel(int inb_value = 0 , discrete_parametric iident = CATEGORICAL ,
                            int iinf_bound = I_DEFAULT , int isup_bound = I_DEFAULT ,
                            double iparameter = D_DEFAULT, double iprobability = D_DEFAULT)
    :DiscreteParametric(inb_value , iident , iinf_bound , isup_bound , iparameter , iprobability)
    { frequency_distribution = NULL; }
    DiscreteParametricModel(discrete_parametric iident , int iinf_bound , int isup_bound ,
                            double iparameter , double iprobability ,
                            double cumul_threshold = CUMUL_THRESHOLD)
    :DiscreteParametric(iident , iinf_bound , isup_bound , iparameter , iprobability , cumul_threshold)
    { frequency_distribution = NULL; }
    DiscreteParametricModel(int iinf_bound , int ino_segment , int isequence_length)
    :DiscreteParametric(iinf_bound , ino_segment , isequence_length)
    { frequency_distribution = NULL; }
    DiscreteParametricModel(const FrequencyDistribution &histo);
    DiscreteParametricModel(const Distribution &dist)
    :DiscreteParametric(dist) { frequency_distribution = NULL; }
    DiscreteParametricModel(const DiscreteParametric &dist)
    :DiscreteParametric(dist) { frequency_distribution = NULL; }
    DiscreteParametricModel(const Distribution &dist , const FrequencyDistribution *histo);
    DiscreteParametricModel(const DiscreteParametric &dist , const FrequencyDistribution *histo);
    DiscreteParametricModel(const DiscreteParametricModel &dist , bool data_flag = true);
    ~DiscreteParametricModel();
    DiscreteParametricModel& operator=(const DiscreteParametricModel &dist);

    DiscreteDistributionData* extract_data(StatError &error) const;

    static DiscreteParametricModel* ascii_read(StatError &error , const std::string path ,
                                               double cumul_threshold = CUMUL_THRESHOLD);

    std::ostream& line_write(std::ostream &os) const;

    std::ostream& ascii_write(std::ostream &os , bool exhaustive = false) const;
    bool ascii_write(StatError &error , const std::string path , bool exhaustive = false) const;
    bool spreadsheet_write(StatError &error , const std::string path) const;
    bool plot_write(StatError &error , const char *prefix , const char *title = NULL) const;
    MultiPlotSet* get_plotable() const;

    DiscreteDistributionData* simulation(StatError &error , int nb_element) const;

    DiscreteDistributionData* get_frequency_distribution() const { return frequency_distribution; }
  };


  // \brief Frequency distribution (discrete histogram)

  class STAT_TOOL_API DiscreteDistributionData : public StatInterface , public FrequencyDistribution {

    friend class DiscreteParametricModel;

    friend std::ostream& operator<<(std::ostream &os , const DiscreteDistributionData &histo)
    { return histo.ascii_write(os); }

  private :

    DiscreteParametricModel *distribution;  // pointer on a DiscreteParametricModel object

    std::ostream& ascii_write(std::ostream &os , bool exhaustive , bool file_flag) const;

  public :

    DiscreteDistributionData(int inb_value = 0)
    :FrequencyDistribution(inb_value) { distribution = NULL; }
    DiscreteDistributionData(const Distribution &dist)
    :FrequencyDistribution(dist) { distribution = NULL; }
    DiscreteDistributionData(const FrequencyDistribution &histo)
    :FrequencyDistribution(histo) { distribution = NULL; }
    DiscreteDistributionData(int inb_element , int *ielement)
    :FrequencyDistribution(inb_element , ielement) { distribution = NULL; }
    DiscreteDistributionData(const std::vector<int> &ielement)
    :FrequencyDistribution(ielement) { distribution = NULL; }
    DiscreteDistributionData(const FrequencyDistribution &histo ,
                             frequency_distribution_transformation transform ,
                             int param , rounding mode = FLOOR)
    :FrequencyDistribution(histo , transform , param , mode) { distribution = NULL; }
    DiscreteDistributionData(int nb_histo , const FrequencyDistribution **phisto)
    :FrequencyDistribution(nb_histo , phisto) { distribution = NULL; }
    DiscreteDistributionData(const FrequencyDistribution &histo , const Distribution *dist);
    DiscreteDistributionData(const FrequencyDistribution &histo , const DiscreteParametric *dist);
    DiscreteDistributionData(const DiscreteDistributionData &histo , bool model_flag = true);
    ~DiscreteDistributionData();
    DiscreteDistributionData& operator=(const DiscreteDistributionData &histo);

    DiscreteParametricModel* extract_model(StatError &error) const;

    static DiscreteDistributionData* ascii_read(StatError &error , const std::string path);

    std::ostream& line_write(std::ostream &os) const;

    std::ostream& ascii_write(std::ostream &os , bool exhaustive = false) const;
    bool ascii_write(StatError &error , const std::string path , bool exhaustive = false) const;
    bool spreadsheet_write(StatError &error , const std::string path) const;
    bool plot_write(StatError &error , const char *prefix , const char *title = NULL) const;
    MultiPlotSet* get_plotable() const;

    DiscreteParametric* get_distribution() const { return distribution; }
  };


  /// \brief Continuous parametric distribution model

  class STAT_TOOL_API ContinuousParametricModel : public StatInterface , public ContinuousParametric {

    friend class Distribution;  // Hack for Windows
    friend class ContinuousDistributionData;  // Hack for Windows

    friend std::ostream& operator<<(std::ostream &os , const ContinuousParametricModel &dist)
    { return dist.ascii_write(os , false , false); }

  private :

    ContinuousDistributionData *histogram;  // pointer on a ContinuousDistributionData object

    std::ostream& ascii_write(std::ostream &os , bool exhaustive , bool file_flag) const;
    std::ostream& spreadsheet_write(std::ostream &os) const;
    bool plot_write(StatError &error , const char *prefix , const char *title ,
                    const ContinuousDistributionData *histo) const;    
    MultiPlotSet* get_plotable(const ContinuousDistributionData *histo) const;
    
  public :

    ContinuousParametricModel(continuous_parametric iident = GAUSSIAN ,
                              double ilocation = D_INF , double idispersion = D_DEFAULT ,
                              double izero_probability = D_DEFAULT , angle_unit iunit = DEGREE)
    :ContinuousParametric(iident , ilocation , idispersion , izero_probability , iunit)
       {histogram = NULL; }
    ContinuousParametricModel(const ContinuousParametric &dist)
    :ContinuousParametric(dist) {histogram = NULL; }
    ContinuousParametricModel(const ContinuousParametric &dist,
                              const Histogram* histo);
    ContinuousParametricModel(const ContinuousParametricModel &dist,
                              bool data_flag = true);
    ~ContinuousParametricModel();
    ContinuousParametricModel& operator=(const ContinuousParametricModel &dist);

    ContinuousDistributionData* extract_data(StatError &error) const;

    static ContinuousParametricModel* ascii_read(StatError &error , const std::string path);

    std::ostream& line_write(std::ostream &os) const;

    std::ostream& ascii_write(std::ostream &os , bool exhaustive = false) const;
    bool ascii_write(StatError &error , const std::string path , bool exhaustive = false) const;
    bool spreadsheet_write(StatError &error , const std::string path) const;
    bool plot_write(StatError &error, const char *prefix, const char *title = NULL) const;
    MultiPlotSet* get_plotable() const;

    std::pair<ContinuousDistributionData, std::vector<double> > simulation(StatError& error, 
                                                                           int sample_size) const;
                                   
    ContinuousDistributionData* get_histogram() const { return histogram; }
  };

  /// \brief Histogram (for ContinuousParametricModel)

  class STAT_TOOL_API ContinuousDistributionData : public StatInterface , public Histogram {

    friend class ContinuousParametricModel;

    friend std::ostream& operator<<(std::ostream &os , const ContinuousDistributionData &histo)
    { return histo.Histogram::ascii_print(os); }

  private :

    ContinuousParametricModel *distribution;  // pointer on a ContinuousParametricModel object

  public :

    ContinuousDistributionData(int inb_bin = 0)
    :Histogram(inb_bin) { distribution = NULL; }
    ContinuousDistributionData(const FrequencyDistribution &histo)
    :Histogram(histo) { distribution = NULL; }
    ContinuousDistributionData(const Histogram &histo)
    :Histogram(histo) { distribution = NULL; }
    ContinuousDistributionData(const Histogram &histo , const ContinuousParametric *dist);
    ContinuousDistributionData(const Histogram &histo , const ContinuousParametricModel *dist);
    ContinuousDistributionData(const ContinuousDistributionData &histo , bool model_flag = true);
    ~ContinuousDistributionData();
    ContinuousDistributionData& operator=(const ContinuousDistributionData &histo);

    ContinuousParametricModel* extract_model(StatError &error) const;

    std::ostream& line_write(std::ostream &os) const;
    std::ostream& ascii_write(std::ostream &os , bool exhaustive = false) const;
    bool ascii_write(StatError &error , const std::string path , bool exhaustive = false) const;
    bool spreadsheet_write(StatError &error , const std::string path) const;

    /// @brief  Plot of a DiscreteDistributionData object using Gnuplot
    bool plot_write(StatError &error , const char *prefix , const char *title = NULL) const;
    /// @brief Plot of a ContinuousDistributionData object
    MultiPlotSet* get_plotable() const;

    ContinuousParametricModel* get_distribution() const { return distribution; }
  };



};  // namespace stat_tool



#endif
