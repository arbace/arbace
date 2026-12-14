function logged(target: any, key: string, desc: PropertyDescriptor): PropertyDescriptor {
  const f = desc.value;
  desc.value = function (this: any, ...args: any[]) {
    (target.constructor as any).calls.push(key);
    return f.apply(this, args);
  };
  return desc;
}

export class Greeter {
  static calls: string[] = [];
  constructor(private readonly name: string) {}
  @logged
  greet(): string {
    return "hello, " + this.name;
  }
}
