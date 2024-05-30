import Config.Core as cepgen


process = cepgen.Module('superchic',
    processParameters = cepgen.Parameters(
        process = 59,
        softSurvivalEffects = 4,
    ),
    inKinematics = cepgen.Parameters(
        pdgIds = (2212, 2212),
        #pdgIds = (10082208, 10082208),
        #pdgIds = (10082208, 2212),
        sqrtS = 13.e3,
    )
)
