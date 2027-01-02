// quazal_step_again.h -- steps whose text stands in one function more than once
#ifndef CAMPAIGN_QUAZAL_STEP_AGAIN_H
#define CAMPAIGN_QUAZAL_STEP_AGAIN_H

// FAKEMATCH: QUAZAL_STEP(Class, Name); the original was built without string pooling, so that each text stands alone
#define QUAZAL_STEP_AGAIN(Class, Name, Text) \
    StepSequenceJob::Step(static_cast<StepSequenceJob::Method>(&Class::Name), Text)

#endif // CAMPAIGN_QUAZAL_STEP_AGAIN_H
