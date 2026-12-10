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


#define _USE_MATH_DEFINES // for C++ win to get M_PI in cmath
#include <cmath>

#include <sstream>
#include <fstream>
#include <string>

#include <boost/tokenizer.hpp>
#include <boost/algorithm/string/trim.hpp>
#include <boost/algorithm/string/classification.hpp>

#include "distribution.h"
#include "stat_label.h"

using namespace std;
using namespace boost;


namespace stat_tool {

/*--------------------------------------------------------------*/
/**
 *  \brief Constructor of the ContinuousParametricModel class.
 *         Add an Histogram to an existing instance of ContinuousParametric
 *
 *  \param[in] dist         Reference to a ContinuousParametric,
 *  \param[in] histo        Pointer to a Histogram
 */
/*--------------------------------------------------------------*/  

ContinuousParametricModel::ContinuousParametricModel(const ContinuousParametric &dist, 
                                                     const Histogram* histo)
: ContinuousParametric(dist) 
{
  if (histo == NULL)
    histogram = NULL;
  else
    histogram = new ContinuousDistributionData(*histo);
}

/*--------------------------------------------------------------*/
/**
 *  \brief Destructor of the ContinuousParametricModel class.
 */
/*--------------------------------------------------------------*/

ContinuousParametricModel::~ContinuousParametricModel()

{
  if (histogram != NULL) {
    delete histogram; 
  }
}

/*--------------------------------------------------------------*/
/**
 *  \brief Assignment operator of the ContinuousParametricModel class.
 *
 *  \param[in] dist reference on a ContinuousParametricModel object.
 *
 *  \return         ContinuousParametricModel object.
 */
/*--------------------------------------------------------------*/

ContinuousParametricModel& ContinuousParametricModel::operator=(const ContinuousParametricModel &dist)

{
  if (&dist != this) {
    ContinuousParametric::operator=(dist);
  }

  return *this;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Construction of a ContinuousParametricModel object from a file.
 *
 *  \param[in] error reference on a StatError object,
 *  \param[in] path  file path.
 *
 *  \return          ContinuousParametricModel object.
 */
/*--------------------------------------------------------------*/

ContinuousParametricModel* ContinuousParametricModel::ascii_read(StatError &error , const string path)

{
  string buffer;
  size_t position;
  bool status;
  int line;
  ContinuousParametric *pdist;
  ContinuousParametricModel *dist;
  ifstream in_file(path.c_str());


  dist = NULL;
  error.init();

  if (!in_file) {
    error.update(STAT_error[STATR_FILE_NAME]);
  }

  else {
    status = true;
    line = 0;

    pdist = ContinuousParametric::parsing(error , in_file , line , AUTOREGRESSIVE_MODEL);

    if (!pdist) {
      status = false;
    }

    while (getline(in_file , buffer)) {
      line++;

#     ifdef DEBUG
      cout << line << " " << buffer << endl;
#     endif

      position = buffer.find('#');
      if (position != string::npos) {
        buffer.erase(position);
      }
      if (!(trim_right_copy_if(buffer , is_any_of(" \t")).empty())) {
        status = false;
        error.update(STAT_parsing[STATP_FORMAT] , line);
      }
    }

    if (status) {
      dist = new ContinuousParametricModel(*pdist);
    }

    delete pdist;
  }

  return dist;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Writing on a single line of a ContinuousParametricModel object.
 *
 *  \param[in,out] os stream.
 */
/*--------------------------------------------------------------*/

ostream& ContinuousParametricModel::line_write(ostream &os) const

{
  os << STAT_continuous_distribution_word[ident];

  switch (ident) {

  case GAMMA : {
    os << "   " << STAT_word[STATW_SHAPE] << ": " << shape
       << "   " << STAT_word[STATW_SCALE] << ": " << scale;
    break;
  }

  case INVERSE_GAUSSIAN : {
    os << "   " << STAT_word[STATW_MEAN] << ": " << location
       << "   " << STAT_word[STATW_SCALE] << ": " << scale;
    break;
  }

  case GAUSSIAN : {
    os << "   " << STAT_word[STATW_MEAN] << ": " << location
       << "   " << STAT_word[STATW_STANDARD_DEVIATION] << ": " << dispersion;
    break;
  }

  case VON_MISES : {
    os << "   " << STAT_word[STATW_MEAN_DIRECTION] << ": " << location
       << "   " << STAT_word[STATW_CONCENTRATION] << ": " << dispersion;
    break;
  }

  case ZERO_INFLATED_GAMMA : {
    os << "   " << STAT_word[STATW_ZERO_PROBABILITY] << ": " << zero_probability
       << "   " << STAT_word[STATW_SHAPE] << ": " << shape
       << "   " << STAT_word[STATW_SCALE] << ": " << scale;
    break;
  }

  case LINEAR_MODEL : {
    os << "   " << STAT_word[STATW_INTERCEPT] << ": " << intercept
       << "   " << STAT_word[STATW_SLOPE] << ": " << slope;
    break;
  }

  case AUTOREGRESSIVE_MODEL : {
    os << "   " << STAT_word[STATW_MEAN] << ": " << location
       << "   " << STAT_word[STATW_AUTOREGRESSIVE_COEFF] << ": " << autoregressive_coeff;
    break;
  }
  }

  return os;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Writing of a continuous parametric distribution.
 *
 *  \param[in,out] os         stream,
 *  \param[in]     exhaustive flag detail level,
 *  \param[in]     file_flag  flag file.
 */
/*--------------------------------------------------------------*/

ostream& ContinuousParametricModel::ascii_write(ostream &os , bool exhaustive ,
                                                bool file_flag) const

{
  os << "\n";
  ascii_parameter_print(os , file_flag);

  os << "\n";
  ascii_characteristic_print(os , file_flag);

  if (exhaustive) {
    ContinuousParametricModel model(*this);

    os << "\n";
    if (file_flag) {
      os << "# ";
    }
    os << "  | " << STAT_label[STATL_CUMULATIVE] << " " << STAT_label[STATL_DISTRIBUTION] << " "
       << STAT_label[STATL_FUNCTION] << endl;

    model.ascii_print(os , file_flag , true , NULL , NULL);
  }

  return os;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Writing of a ContinuousParametricModel object.
 *
 *  \param[in,out] os         stream,
 *  \param[in]     exhaustive flag detail level.
 */
/*--------------------------------------------------------------*/

ostream& ContinuousParametricModel::ascii_write(ostream &os , bool exhaustive) const

{
  return ascii_write(os , exhaustive , false);
}


/*--------------------------------------------------------------*/
/**
 *  \brief Writing of a ContinuousParametricModel object in a file.
 *
 *  \param[in] error      reference on a StatError object,
 *  \param[in] path       file path,
 *  \param[in] exhaustive flag detail level.
 *
 *  \return               error status.
 */
/*--------------------------------------------------------------*/

bool ContinuousParametricModel::ascii_write(StatError &error , const string path ,
                                            bool exhaustive) const

{
  bool status;
  ofstream out_file(path.c_str());


  error.init();

  if (!out_file) {
    status = false;
    error.update(STAT_error[STATR_FILE_NAME]);
  }

  else {
    status = true;
    ascii_write(out_file , exhaustive , true);
  }

  return status;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Writing of a continuous parametric distribution at the spreadsheet format.
 *
 *  \param[in,out] os stream.
 */
/*--------------------------------------------------------------*/

ostream& ContinuousParametricModel::spreadsheet_write(ostream &os) const

{
  os << "\n";
  spreadsheet_parameter_print(os);

  os << "\n";
  spreadsheet_characteristic_print(os);

  return os;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Writing of a ContinuousParametricModel object in a file at the spreadsheet format.
 *
 *  \param[in] error reference on a StatError object,
 *  \param[in] path  file path.
 *
 *  \return          error status.
 */
/*--------------------------------------------------------------*/

bool ContinuousParametricModel::spreadsheet_write(StatError &error , const string path) const

{
  bool status;
  ofstream out_file(path.c_str());


  error.init();

  if (!out_file) {
    status = false;
    error.update(STAT_error[STATR_FILE_NAME]);
  }

  else {
    status = true;
    spreadsheet_write(out_file);
  }

  return status;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Plot of a continuous parametric distribution using Gnuplot.
 *
 *  \param[in] error  reference on a StatError object,
 *  \param[in] prefix file prefix,
 *  \param[in] title  figure title,
 *  \param[in] dist   pointer on a ContinuousParametric object.
 *
 *  \return           error status.
 */
/*--------------------------------------------------------------*/

bool ContinuousParametricModel::plot_write(StatError &error , const char *prefix , const char *title ,
                                           const ContinuousParametric *dist) const

{
  bool status;
  int i;
  double max;
  SinglePlot plot;
  ostringstream *data_file_name;
  ContinuousParametricModel model(*this);


  error.init();

  data_file_name = new ostringstream[2];
  data_file_name[0] << prefix << 0 << ".dat";

  // writing of the data file

  status = model.plot_print((data_file_name[0].str()).c_str() , NULL , NULL);

  if (status) {

    // computation of the maximum of the probability density function

    max = 0.;
    model.plotable_write(plot , NULL , NULL);
    for (i = 0;i < plot.get_size();i++) {
      if (plot.get_y(i) > max) {
        max = plot.get_y(i);
      }
    }

    // writing of the script files

    for (i = 0;i < 2;i++) {
      ostringstream file_name[2];

      switch (i) {
      case 0 :
        file_name[0] << prefix << ".plot";
        break;
      case 1 :
        file_name[0] << prefix << ".print";
        break;
      }

      ofstream out_file((file_name[0].str()).c_str());

      if (i == 1) {
        out_file << "set terminal postscript" << endl;
        file_name[1] << label(prefix) << ".ps";
        out_file << "set output \"" << file_name[1].str() << "\"\n\n";
      }

      out_file << "set border 15 lw 0\n" << "set tics out\n" << "set xtics nomirror\n"
               << "set title";
      if (title) {
        out_file << " \"" << title << "\"";
      }
      out_file << "\n\n";

      out_file << "plot [" << model.min_value << ":" << model.max_value << "] [0:"
               << (int)(max * YSCALE) + 1 << "] \""
               << label((data_file_name[0].str()).c_str()) << "\" using 1:2 title \""
               << STAT_label[STATL_DISTRIBUTION];
      plot_title_print(out_file);
      out_file << "\" with lines" << endl;

      if (i == 1) {
        out_file << "\nset terminal x11" << endl;
      }
      out_file << "\npause 0 \"" << STAT_label[STATL_END] << "\"" << endl;
    }
  }

  delete [] data_file_name;

  if (!status) {
    error.update(STAT_error[STATR_FILE_PREFIX]);
  }

  return status;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Plot of a ContinuousParametricModel object using Gnuplot.
 *
 *  \param[in] error  reference on a StatError object,
 *  \param[in] prefix file prefix,
 *  \param[in] title  figure title.
 *
 *  \return           error status.
 */
/*--------------------------------------------------------------*/

bool ContinuousParametricModel::plot_write(StatError &error , const char *prefix ,
                                           const char *title) const

{
  return plot_write(error , prefix , title , NULL);
}


/*--------------------------------------------------------------*/
/**
 *  \brief Plot of a continuous parametric distribution.
 *
 *  \return         MultiPlotSet object.
 */
/*--------------------------------------------------------------*/

MultiPlotSet* ContinuousParametricModel::get_plotable() const

{
  int i, plot_id = 0;
  double max;
  ostringstream title , legend;
  ContinuousParametricModel model(*this);
  MultiPlotSet *plot_set;


  plot_set = new MultiPlotSet(1);
  MultiPlotSet &plot = *plot_set;


  title.str("");
  title << STAT_label[STATL_DISTRIBUTION];
  /* if (dist) {
    title << " " << STAT_label[STATL_FIT];
  }*/
  plot.title = title.str();

  plot.border = "15 lw 0";

  plot[0].resize(1);

  if (histogram != NULL) {
    plot[0].resize(2);
    histogram->plotable_write(plot[0][plot_id++]);
  }

  legend.str("");
  legend << STAT_label[STATL_DISTRIBUTION];
  model.plot_title_print(legend);
  plot[0][plot_id].legend = legend.str();

  plot[0][plot_id].style = "linespoints";

  model.plotable_write(plot[0][plot_id] , NULL , NULL);

  plot[0].xrange = Range(model.min_value , model.max_value);

  max = 0.;
  for (i = 0;i < plot[0][plot_id].get_size();i++) {
    if (plot[0][0].get_y(i) > max) {
      max = plot[0][0].get_y(i);
    }
  }
  plot[0].yrange = Range(0. , max);

  return plot_set;
}


/*--------------------------------------------------------------*/
/**
 *  \brief Constructor of the ContinuousDistributionData class.
 *         Add a ContinuousParametric to an existing instance of Histogram
 *
 *  \param[in] histo         Reference to a Histogram,
 *  \param[in] dist          Pointer to a ContinuousParametric
 */
/*--------------------------------------------------------------*/  

ContinuousDistributionData::ContinuousDistributionData(const Histogram &histo , 
                                                       const ContinuousParametric *dist)
: Histogram(histo) 
{
  if (dist == NULL)
    distribution = NULL;
  else
    distribution = new ContinuousParametricModel(*dist);
}                                                       


/*--------------------------------------------------------------*/
/**
 *  \brief Constructor of the ContinuousDistributionData class.
 *         Add a ContinuousParametricModel to an existing instance of Histogram
 *
 *  \param[in] histo         Reference to a Histogram,
 *  \param[in] dist          Pointer to a ContinuousParametricModel
 */
/*--------------------------------------------------------------*/  

ContinuousDistributionData::ContinuousDistributionData(const Histogram &histo , 
                                                       const ContinuousParametricModel *dist)
: Histogram(histo) 
{
  if (dist == NULL)
    distribution = NULL;
  else
    distribution = new ContinuousParametricModel(*dist);
}                                                       


/*--------------------------------------------------------------*/
/**
 *  \brief Destructor of the ContinuousDistributionData class.
 */
/*--------------------------------------------------------------*/

ContinuousDistributionData::~ContinuousDistributionData()

{
  if (distribution != NULL) 
    delete distribution; 
}

};  // namespace stat_tool
