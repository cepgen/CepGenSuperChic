import Config.Core as cepgen


process = cepgen.Module('superchic',
    processParameters = cepgen.Parameters(
        process = 59,
    ),
    inKinematics = cepgen.Parameters(
        sqrtS = 13.e3,
    )
)
