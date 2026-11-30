// ======================================================================
// \title Os/Zephyr/DefaultRawTime.cpp
// \brief sets default Os::RawTime Zephyr implementation via linker
// ======================================================================
#include "Os/Delegate.hpp"
#include "fprime-zephyr/Os/RawTime.hpp"

namespace Os {

//! \brief get a delegate for RawTimeInterface backed by Zephyr uptime
//! \param aligned_new_memory: aligned memory to fill
//! \param to_copy: pointer to copy-constructor input
//! \param source: ignored; this implementation uses the Zephyr uptime clock
//! \return: pointer to delegate
RawTimeInterface *RawTimeInterface::getDelegate(RawTimeHandleStorage& aligned_new_memory,
                                                const RawTimeInterface* to_copy,
                                                RawTimeSource source) {
    // This Zephyr implementation reads the uptime clock; it does not select a
    // different clock based on the requested source.
    (void)source;
    return Os::Delegate::makeDelegate<RawTimeInterface, Os::Zephyr::RawTime::ZephyrRawTime, RawTimeHandleStorage>(
            aligned_new_memory, to_copy
    );
}

}  // namespace Os