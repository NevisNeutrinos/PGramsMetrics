//
// Created by Jon Sensenig on 9/5/25.
//

#ifndef HISTOGRAM_HELPER_H
#define HISTOGRAM_HELPER_H

#include "histogram.pb.h"
#include <cmath>

class HistogramHelper {
public:
    explicit HistogramHelper(metrics::histogram& h);

    void fill(int value);

private:
    metrics::histogram& hist_;

    void initialize();
};

#endif //HISTOGRAM_HELPER_H
