//
// Created by Jon Sensenig on 9/5/25.
//

#include "histogram_helper.h"

HistogramHelper::HistogramHelper(metrics::histogram& h)
    : hist_(h)
{
    initialize();
}

void HistogramHelper::initialize() {
    hist_.clear_bins();
    for (int i = 0; i < hist_.num_bins(); i++) {
        hist_.add_bins(0);
    }
    hist_.set_below_range_count(0);
    hist_.set_above_range_count(0);
}

void HistogramHelper::fill(int value) {
    if (value < hist_.min_value()) {
        hist_.set_below_range_count(hist_.below_range_count() + 1);
    } else if (value > hist_.max_value()) {
        hist_.set_above_range_count(hist_.above_range_count() + 1);
    } else {
        int index = static_cast<int>(std::floor((value - hist_.min_value()) / hist_.bin_width()));
        if (index >= 0 && index < hist_.num_bins()) {
            hist_.set_bins(index, hist_.bins(index) + 1);
        }
    }
}
