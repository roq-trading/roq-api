/* Copyright (c) 2017-2026, Hans Erik Thrane */

/* !!! THIS FILE HAS BEEN AUTO-GENERATED !!! */

#pragma once

#include <cstdint>

namespace roq {

//! Enumeration of batch control types
enum class Batch : uint8_t {
  UNDEFINED = 0,
  CONTINUE,  //!< Continue
  COMMIT,    //!< Commit
};

}  // namespace roq
