exports.name = "a";
exports.partial = true;
const b = require("./b.cjs");
exports.partial = false;
module.exports = "a sees " + b;
