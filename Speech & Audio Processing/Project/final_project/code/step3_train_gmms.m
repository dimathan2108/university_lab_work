function models = step3_train_gmms(db, numMix, covType, regVal)
% db from step2_build_db
% numMix: number of Gaussian components (e.g., 8, 16, 32)
% covType: "diagonal" or "full"
% regVal: small regularization to avoid singular covariance

    if nargin < 2, numMix = 16; end
    if nargin < 3, covType = "diagonal"; end
    if nargin < 4, regVal = 1e-6; end

    models = struct();
    models.speakers = db.speakers;
    models.gmm = cell(numel(db.speakers), 1);
    models.numMix = numMix;
    models.covType = covType;

    opts = statset("MaxIter", 200, "TolFun", 1e-4, "Display", "final");

    for s = 1:numel(db.speakers)
        X = db.X{s};  % [N x D]
        fprintf("Training GMM for %s with %d mixtures...\n", db.speakers{s}, numMix);

        % fitgmdist expects double
        X = double(X);

        gm = fitgmdist(double(X), numMix, ...
    "CovarianceType", "diagonal", ...
    "RegularizationValue", 1e-6, ...
    "Options", opts, ...
    "Replicates", 2);

        models.gmm{s} = gm;
    end
end
