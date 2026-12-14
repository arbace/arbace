import { sep } from "path";
export const forms = () => [sep, require.main === module, require.main == module, require.main !== module, require.main != module, module === require.main];
